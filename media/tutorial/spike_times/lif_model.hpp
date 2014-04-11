#include <iostream>
#include <sstream>
#include <iterator>
#include <stdexcept>
#include <limits>

class lif_model {

private:
  void lif(double &v, const double &s, const double &n);

  double t; //current time
  double v; //membrane voltage set to reset potential
  double i_a; //adaptation current
  std::vector<double> stimulus;
  double dt; //s
  double n;
  double noiseScale;
  double D; //noise strenght

public:
  double tau; //s 
  double v_r; //reset potential V
  double v_t; //firing threshold V
  double i_offset; //offsetCurrent
  Random r;
  double da; //adaptation increment
  double tau_a; //adaptation time contant

  void next(double &v, const double &stimulus);
  std::vector<double> next(double &v, double &s,  std::vector<double> &spikeTimes,const int &steps, std::vector<double> &stimulus); 
  std::vector<double> next(double &v, std::vector<double> &spikeTimes, std::vector<double> &stimulus);

};
