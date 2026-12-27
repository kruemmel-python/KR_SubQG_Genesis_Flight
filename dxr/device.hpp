#pragma once
#define NOMINMAX
#include <windows.h>
#include <dxgi1_6.h>
#include <d3d12.h>
#include <wrl/client.h>
#include <cstdio>
using Microsoft::WRL::ComPtr;
static ComPtr<ID3D12Device5> selectGPU(){
    ComPtr<IDXGIFactory6> factory;
    ComPtr<ID3D12Device5> best;
    if(FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&factory))))return {};
    for(UINT i=0;;i++){
        ComPtr<IDXGIAdapter1> gpu;
        if(FAILED(factory->EnumAdapterByGpuPreference(i,DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,IID_PPV_ARGS(&gpu))))break;
        DXGI_ADAPTER_DESC1 desc{};gpu->GetDesc1(&desc);
        if(desc.Flags&DXGI_ADAPTER_FLAG_SOFTWARE)continue;
        ComPtr<ID3D12Device5> d;
        if(FAILED(D3D12CreateDevice(gpu.Get(),D3D_FEATURE_LEVEL_12_0,IID_PPV_ARGS(&d))))continue;
        D3D12_FEATURE_DATA_D3D12_OPTIONS5 caps{};
        D3D12_FEATURE_DATA_SHADER_MODEL sm{D3D_SHADER_MODEL_6_5};
        if(FAILED(d->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS5,&caps,sizeof(caps)))||
           FAILED(d->CheckFeatureSupport(D3D12_FEATURE_SHADER_MODEL,&sm,sizeof(sm))))continue;
        printf("DXR adapter=%ls tier=%d shaderModel=%x\n",desc.Description,int(caps.RaytracingTier),int(sm.HighestShaderModel));
        if(!best&&caps.RaytracingTier>=D3D12_RAYTRACING_TIER_1_1&&sm.HighestShaderModel>=D3D_SHADER_MODEL_6_5)best=d;
    }
    return best;
}
#ifdef PROBE
int main(){return selectGPU()?0:1;}
#endif
