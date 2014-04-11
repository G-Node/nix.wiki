#include "lif_model.hpp"

class lif_model{

public:
  
  void getStimulus(SampleDataD &s){
    stimulus.copy(s);
  }


  void setStepsize(double &stepsize){
    dt = stepsize;
    stimulus.resize((int)1,0.0,dt,0.0);
    setNoiseStrength(D);
  }

  double getStepsize(){
    return dt;
  }

  void setNoiseStrength(double d){
    D = d;
    noiseScale =  sqrt(2*D/dt);
  }

  Lif(){
    dt = 0.0001; //s
    tau = 0.005; //s 
    v_r = 0.0; // reset potential V
    v_t = 1.0; // firing threshold V
    i_offset = 1.6; // offsetCurrent
    v = v_r; //membrane voltage set to reset potential
    t = 0.0; // current time
    D = 0.1;  //noise intensity
    i_a = 0.0; //adaptation current
    da = 0.0; //adaption current increase upon spike
    tau_a = 0.02; //s adaptation time constant
    stimulus.resize((int)1,0.0,dt,0.0);
    n = 0.0;
    setNoiseStrength(D); 
  }

  ~Lif(){};

  void reset(){
    tau = 0.005;
    dt = 0.0001;
    v_r = 0.0;
    v_t = 1.0;
    i_offset = 1.6;
    v = v_r;
    t = 0.0;
    D = 0.05;
    i_a = 0.0;
    da = 0.0; 
    tau_a = 0.02;
    stimulus.resize((int)1,0.0,dt,0.0);
    setNoiseStrength(D);
  }
  
 
};

void Lif::lif(double &v, const double &stim, const double &n ){
  // i_a -= i_a - dt/tau_a * (i_a); //adaptation current
  //v += dt/tau * (-v + v_r + i_offset + stim + n - i_a);
  v += dt*( -v + stim + n + i_offset - i_a)/tau; 
}

void Lif::next(double &v, const double &stim){
  n = noiseScale * r.gaussian();
  lif(v, stim, n);
}

std::vector<double> Lif::next(double &v, EventData &spikeTimes, const double &duration, OuNoise &stim){
  int steps = floor(duration/dt);
  next(v,spikeTimes,steps,stim);
}

void Lif::next(double &v, EventData &spikeTimes, const int &steps, OuNoise &stim){
  double s = 0.0;
  next(v, s, spikeTimes, steps, stim);
}

void Lif::next(double &v, double &s, EventData &spikeTimes, const int &steps, OuNoise &stim){
  if (spikeTimes.stepsize() != dt)
    spikeTimes.setStepsize(dt);
  stim.next(s);
 
  stimulus.resize(steps,t,dt,0.0);
  for (int i = 0;i < steps; i++){
    stim.next(s);
    stimulus[i] = s;
    t += dt;
    if ( v > v_t ){
      v = v_r;
      spikeTimes.push(t);
      i_a += da;
    }
    else{
      next(v,s);
    }
  }
}

void Lif::next(double &v, EventData & spikeTimes, SampleDataD &stim){
  spikeTimes.setStepsize(dt); 
  stimulus.resize(stim.range());
  for (int i = 0;i < stim.size(); i++){
    stimulus[i] = stim[i];
    t += dt;
    if ( v > v_t ){
      v = v_r;
      spikeTimes.push(t);
      i_a += da;
    }
    else{
      next(v,stim[i]);
    }
  }
}
