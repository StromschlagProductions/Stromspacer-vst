// Offline measurement helper; never used by the plugin's audio thread.
#include "SpacerEngine.h"
#include <fstream>
#include <iostream>
#include <vector>
int main(int argc,char** argv) {
    if(argc!=6){std::cerr<<"render sampleRate input-3xN-f64 output-2xN-f64 amount focus\n";return 1;}
    const double sr=std::stod(argv[1]);
    std::ifstream in(argv[2],std::ios::binary|std::ios::ate);if(!in)return 2;
    const auto bytes=in.tellg();if(bytes<=0 || bytes%(3*sizeof(double))!=0)return 3;
    const auto n=size_t(bytes)/(3*sizeof(double));in.seekg(0);
    std::vector<double> l(n),r(n),s(n);in.read(reinterpret_cast<char*>(l.data()),std::streamsize(n*sizeof(double)));in.read(reinterpret_cast<char*>(r.data()),std::streamsize(n*sizeof(double)));in.read(reinterpret_cast<char*>(s.data()),std::streamsize(n*sizeof(double)));if(!in)return 4;
    spacer::Engine e;e.prepare(sr);
    const spacer::Parameters p{std::stof(argv[4]),std::stof(argv[5]),false};
    std::ofstream curve(std::string(argv[3])+".csv");curve<<"seconds";for(int j=0;j<64;++j)curve<<','<<65*std::pow(16000.0/65,j/63.0);curve<<'\n';
    for(size_t offset=0;offset<n;offset+=257) {
        double* main[2]{l.data()+offset,r.data()+offset};const double* side[1]{s.data()+offset};
        e.process(main,2,int(std::min(size_t(257),n-offset)),side,1,p);
        if((offset/257)%8==0){curve<<double(offset)/sr;for(int j=0;j<64;++j)curve<<','<<e.responseDb(65*std::pow(16000.0/65,j/63.0));curve<<'\n';}
    }
    std::ofstream out(argv[3],std::ios::binary);out.write(reinterpret_cast<const char*>(l.data()),std::streamsize(n*sizeof(double)));out.write(reinterpret_cast<const char*>(r.data()),std::streamsize(n*sizeof(double)));return out?0:5;
}
