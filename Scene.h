#pragma once
constexpr double tau=6.283185307179586;
struct Scene {
    inline static constexpr const char* names[]={"Core","Load","Lines","Corona","Bloom"};
    inline static constexpr std::array<double,5> defaults={.76,.29,.45,.16,.79};
    double demand=0,field=0,spark=0,air=0;
    void step(double t,double fs,const auto& p,double n) {
        double cycle=.48+.31*std::sin(.39*t)+.21*std::sin(.79*t+.81);
        demand+=(cycle-demand)*1.6/fs;
        field=p[1]*(.58+.76*demand);
        if(n>1-(.3+demand*2)/fs) spark=1;
        spark-=spark*17/fs;
        air+=(n-air)*3700/fs;
    }
    // Harmonic weights and saturation curve from s2000591/kirjasto Voimala.h.
    static double core(double a,double load) {
        double h=std::sin(a)+.35*std::sin(3*a)+.18*std::sin(5*a)+.08*std::sin(7*a);
        h+=.6*std::sin(2*a+.3)*(.5+load);
        double drive=.5+4*load*load;
        return .8*std::tanh(h*drive)/std::tanh(drive);
    }
    void voice(const auto& v,const auto& p,double t,double n,double& l,double& r) {
        double a=v.phase,b=v.companion;
        double wind=.5+.5*std::sin(.35*t+v.drift*4+.64*std::sin(.73*t));
        double steel=p[0]*core(a,field);
        double line=p[2]*(.43*core(b,.14)+wind*(.26*std::sin(2*b)+
            .18*std::sin(3*b)+.11*std::sin(6*b+.8*std::sin(t*.72))));
        double buzz=p[3]*(.025+.15*field+.24*spark)*n*std::pow(std::sin(a),8);
        double gain=.68*v.amp;
        l+=gain*((steel+buzz)*(1-v.pan*.56)+line*(1+v.pan));
        r+=gain*((steel+buzz)*(1+v.pan*.56)+line*(1-v.pan));
    }
    void environment(const auto& p,double,double t,double,double n,double m,
                     double& l,double& r,double env) {
        double x=p[3]*env*(.018+.12*spark+.04*demand);
        l+=x*(air+.24*n)*(1+.5*std::sin(.6*t));
        r+=x*(air+.24*m)*(1-.5*std::sin(.6*t));
    }
};
