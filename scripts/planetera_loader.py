"""Compile a CPU-only probe of ObjMesh::load_from_obj. Requires C++20."""
from pathlib import Path
import tempfile,subprocess,sys,json
root=Path(__file__).resolve().parents[1]
src=(root/'src/main.kr').read_text(encoding='utf-8-sig')
doc=root/'docs/planetera_art'
models=json.loads((doc/'models.json').read_text())
loader=src[src.index('struct ObjMat {'):src.index('    void draw_shaded(')]
# No GPU state needed by the file reader
loader=loader.replace('#include "mesh_rays.hpp"','struct RayTree {}; using GLuint=unsigned;')
probe="""#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <array>
#include <unordered_map>
#include <filesystem>
#include <cmath>
#include <chrono>
#include <cassert>
namespace fs=std::filesystem;
"""+loader+"""
};
int main(int argc,char**argv){
    for(int i=1;i<argc;i+=3){
        auto start=std::chrono::steady_clock::now();
        ObjMesh mesh;
        assert(mesh.load_from_obj(std::string("assets/exported/")+argv[i]+".obj"));
        assert(mesh.faceCount==std::stoi(argv[i+1]));
        assert(mesh.mats.size()==std::stoi(argv[i+2])+1);
        assert(mesh.batches[0].empty());
        auto us=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-start).count();
        std::cout<<"PASS "<<argv[i]<<" tris="<<mesh.faceCount<<" materials="<<mesh.mats.size()-1<<" us="<<us<<std::endl;
        for(size_t j=1;j<mesh.mats.size();j++){
            auto &m=mesh.mats[j];
            assert(m.rough>0&&m.rough<=1&&m.metal>0&&m.metal<=1&&m.colorMap.empty());
            assert(!mesh.batches[j].empty());
        }
    }
}
"""
(root/'tmp').mkdir(exist_ok=True)
temp=Path(tempfile.mkdtemp(dir=root/'tmp'))
f=temp/'test.cpp'
f.write_text(probe)
exe=temp/'verify.exe'
subprocess.run([sys.argv[1],'-O2','-static','-std=c++20',str(f),'-o',str(exe)],check=True)
args=[str(x) for k,v in models.items() for x in [k,v["triangles"],len(v['materials'])]]
subprocess.run([str(exe),*args],check=True,cwd=root)
