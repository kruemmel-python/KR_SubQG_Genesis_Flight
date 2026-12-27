#include "device.hpp"
#include "path.h"
#include <vector>
#include <map>
#include <array>
#include <cmath>
#include <cstring>
#include <memory>
#include <algorithm>
using P=std::array<float,4>;
using Buf=ComPtr<ID3D12Resource>;
struct Instance {P lo,hi,x,y,z;};
struct Model {Buf accel; UINT offset;};
static void check(HRESULT hr){if(FAILED(hr))throw hr;}
struct Engine{
    ComPtr<ID3D12Device5> dev=selectGPU();
    ComPtr<ID3D12CommandQueue> queue;
    ComPtr<ID3D12CommandAllocator> alloc;
    ComPtr<ID3D12GraphicsCommandList4> list;
    ComPtr<ID3D12RootSignature> sig;
    ComPtr<ID3D12PipelineState> pipeline;
    ComPtr<ID3D12Fence> fence;
    UINT64 serial=0;
    Buf output,readback,params,materials,scene,desc,scratch;
    std::map<int,Model> models;
    std::vector<P> attributes;
    std::vector<Buf> transient;
    std::vector<Instance> previous;
    Engine(){
        if(!dev)throw E_NOINTERFACE;
        D3D12_COMMAND_QUEUE_DESC q{};
        check(dev->CreateCommandQueue(&q,IID_PPV_ARGS(&queue)));
        check(dev->CreateCommandAllocator(q.Type,IID_PPV_ARGS(&alloc)));
        check(dev->CreateCommandList(0,q.Type,alloc.Get(),nullptr,IID_PPV_ARGS(&list)));
        check(list->Close());
        check(dev->CreateFence(0,D3D12_FENCE_FLAG_NONE,IID_PPV_ARGS(&fence)));
        D3D12_ROOT_PARAMETER roots[4]{};
        for(int i=0;i<4;i++){
            roots[i].ParameterType=i==3?D3D12_ROOT_PARAMETER_TYPE_UAV:D3D12_ROOT_PARAMETER_TYPE_SRV;
            roots[i].Descriptor.ShaderRegister=i==3?0:i;
        }
        D3D12_ROOT_SIGNATURE_DESC rd{4,roots};
        ComPtr<ID3DBlob> blob;
        check(D3D12SerializeRootSignature(&rd,D3D_ROOT_SIGNATURE_VERSION_1,&blob,nullptr));
        check(dev->CreateRootSignature(0,blob->GetBufferPointer(),blob->GetBufferSize(),IID_PPV_ARGS(&sig)));
        D3D12_COMPUTE_PIPELINE_STATE_DESC ps{};
        ps.pRootSignature=sig.Get();ps.CS={codeDXR,sizeof(codeDXR)};
        check(dev->CreateComputePipelineState(&ps,IID_PPV_ARGS(&pipeline)));
    }
    void reserve(Buf& dst,UINT64 bytes,D3D12_RESOURCE_STATES state,D3D12_HEAP_TYPE type=D3D12_HEAP_TYPE_DEFAULT){
        if(dst&&dst->GetDesc().Width>=bytes)return;
        if(dst)transient.push_back(dst);
        D3D12_HEAP_PROPERTIES heap{};heap.Type=type;
        D3D12_RESOURCE_DESC d{};d.Dimension=D3D12_RESOURCE_DIMENSION_BUFFER;
        d.Width=bytes;d.Height=d.DepthOrArraySize=d.MipLevels=d.SampleDesc.Count=1;
        d.Layout=D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
        if(type==D3D12_HEAP_TYPE_DEFAULT)d.Flags=D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
        check(dev->CreateCommittedResource(&heap,D3D12_HEAP_FLAG_NONE,&d,state,nullptr,IID_PPV_ARGS(dst.ReleaseAndGetAddressOf())));
    }
    void upload(Buf& dst,const void* source,size_t size){
        reserve(dst,size,D3D12_RESOURCE_STATE_GENERIC_READ,D3D12_HEAP_TYPE_UPLOAD);
        void* p;D3D12_RANGE empty{};
        check(dst->Map(0,&empty,&p));memcpy(p,source,size);dst->Unmap(0,nullptr);
    }
    void build(Buf& result,const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS& in){
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO info{};
        dev->GetRaytracingAccelerationStructurePrebuildInfo(&in,&info);
        if(!info.ResultDataMaxSizeInBytes)throw E_FAIL;
        reserve(result,info.ResultDataMaxSizeInBytes,D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE);
        reserve(scratch,info.ScratchDataSizeInBytes,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
        D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC b{};
        b.Inputs=in;b.DestAccelerationStructureData=result->GetGPUVirtualAddress();
        b.ScratchAccelerationStructureData=scratch->GetGPUVirtualAddress();
        list->BuildRaytracingAccelerationStructure(&b,0,nullptr);
        D3D12_RESOURCE_BARRIER barrier{};barrier.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;
        list->ResourceBarrier(1,&barrier);
    }
    Model& geometry(const P* data,int root){
        if(models.count(root))return models.at(root);
        Model& m=models[root];m.offset=UINT(attributes.size()/3);
        std::vector<P> vertices;
        int end=int(data[root][3]);
        for(int i=root;i<end;){
            if(data[i+1][3]==0){i+=2;continue;}
            auto a=data[i+2],b=data[i+3],c=data[i+4],em=data[i+5];
            P normal{b[1]*c[2]-b[2]*c[1],b[2]*c[0]-b[0]*c[2],b[0]*c[1]-b[1]*c[0],data[i+1][3]};
            attributes.insert(attributes.end(),{normal,P{a[3],b[3],c[3],em[3]},em});
            for(int j=0;j<3;j++){b[j]+=a[j];c[j]+=a[j];}
            vertices.insert(vertices.end(),{a,b,c});
            i+=6;
        }
        Buf vertex;upload(vertex,vertices.data(),vertices.size()*sizeof(P));transient.push_back(vertex);
        D3D12_RAYTRACING_GEOMETRY_DESC geo{};
        geo.Flags=D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE;
        geo.Triangles.VertexFormat=DXGI_FORMAT_R32G32B32_FLOAT;
        geo.Triangles.VertexCount=UINT(vertices.size());
        geo.Triangles.VertexBuffer={vertex->GetGPUVirtualAddress(),sizeof(P)};
        D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS in{};
        in.Type=D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
        in.Flags=D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE;
        in.NumDescs=1;in.pGeometryDescs=&geo;
        build(m.accel,in);return m;
    }
    void render(const P* data,const Instance* objects,int count,const P* constants,P* image){
        check(alloc->Reset());check(list->Reset(alloc.Get(),pipeline.Get()));
        if(previous.size()!=size_t(count)||memcmp(previous.data(),objects,sizeof(Instance)*count)){
            size_t before=attributes.size();
            std::vector<D3D12_RAYTRACING_INSTANCE_DESC> entries(count);
            for(int i=0;i<count;i++){
                auto& it=objects[i];auto& row=entries[i];
                auto& m=geometry(data,int(it.hi[3])-1);
                float s=1/(it.x[0]*it.x[0]+it.x[1]*it.x[1]+it.x[2]*it.x[2]);
                for(int j=0;j<3;j++){
                    row.Transform[j][0]=it.x[j]*s;row.Transform[j][1]=it.y[j]*s;row.Transform[j][2]=it.z[j]*s;
                }
                row.Transform[0][3]=it.x[3];row.Transform[1][3]=it.y[3];row.Transform[2][3]=it.z[3];
                row.InstanceID=m.offset;row.InstanceMask=255;
                row.AccelerationStructure=m.accel->GetGPUVirtualAddress();
            }
            if(attributes.size()!=before)upload(materials,attributes.data(),attributes.size()*sizeof(P));
            upload(desc,entries.data(),entries.size()*sizeof(entries[0]));
            D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS in{};
            in.Type=D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;
            in.NumDescs=count;in.InstanceDescs=desc->GetGPUVirtualAddress();
            build(scene,in);
            previous.assign(objects,objects+count);
        }
        UINT w=UINT(constants[0][0]),h=UINT(constants[0][1]);
        size_t bytes=size_t(w)*h*sizeof(P);
        upload(params,constants,(286+256*256+256)*sizeof(P));
        reserve(output,bytes,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
        reserve(readback,bytes,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_HEAP_TYPE_READBACK);
        list->SetComputeRootSignature(sig.Get());
        list->SetComputeRootShaderResourceView(0,scene->GetGPUVirtualAddress());
        list->SetComputeRootShaderResourceView(1,materials->GetGPUVirtualAddress());
        list->SetComputeRootShaderResourceView(2,params->GetGPUVirtualAddress());
        list->SetComputeRootUnorderedAccessView(3,output->GetGPUVirtualAddress());
        list->Dispatch((w+7)/8,(h+7)/8,1);
        D3D12_RESOURCE_BARRIER b{};
        b.Transition={output.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE};
        list->ResourceBarrier(1,&b);
        list->CopyBufferRegion(readback.Get(),0,output.Get(),0,bytes);
        std::swap(b.Transition.StateBefore,b.Transition.StateAfter);
        list->ResourceBarrier(1,&b);
        check(list->Close());
        ID3D12CommandList* ptr=list.Get();
        queue->ExecuteCommandLists(1,&ptr);
        check(queue->Signal(fence.Get(),++serial));
        check(fence->SetEventOnCompletion(serial,nullptr));
        check(dev->GetDeviceRemovedReason());
        transient.clear();
        void* p;D3D12_RANGE empty{};
        check(readback->Map(0,nullptr,&p));memcpy(image,p,bytes);readback->Unmap(0,&empty);
    }
};
static std::unique_ptr<Engine> engine;
extern "C" __declspec(dllexport) int traceFrame17(const P* data,const Instance* objects,int count,const P* constants,P* image){
    try{
        if(!engine)engine=std::make_unique<Engine>();
        engine->render(data,objects,count,constants,image);
        return 1;
    }catch(HRESULT hr){printf("DXR unavailable HRESULT=%08lx\n",hr);}
    catch(...){printf("DXR resource failure\n");}
    return 0;
}
extern "C" __declspec(dllexport) void releaseRenderer(){engine.reset();}
