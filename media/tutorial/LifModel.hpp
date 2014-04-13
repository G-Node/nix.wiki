// Copyright © 2014 German Neuroinformatics Node (G-Node)
//
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted under the terms of the BSD License. See
// LICENSE file in the root of the Project.
//
// Author: Jan Grewe <jan.grewe@g-node.org>

#include <iostream>
#include <stdlib.h>
#include <vector>

class LifModel {

public:
  LifModel();
  ~LifModel();
  
  void stepsize(const double stepsize);
  double stepsize() const;
  
  void noise(const double D);
  double noise() const;

  void offset(const double offset);
  double offset() const;

  void next(std::vector<double> &voltage, std::vector<double> &spikeTimes, const int steps, const double stimulus); 
  void next(std::vector<double> &voltage, std::vector<double> &spikeTimes, std::vector<double> &stimulus);

private:
  void lif(const double stimulus, const double noise);
  void next(std::vector<double> &voltage, std::vector<double> &spikeTimes, const double stimulus);

  double t = 0.0; //current time
  double v = 0.0; //membrane voltage set to reset potential
  double i_a = 0.0; //adaptation current
  double dt = 0.0001; //s
  double D = 2.5; //noise strength in A
  double tau = 0.025; // membrane time constant in s 
  double v_r = 0.0; //reset potential in V
  double v_t = 1.0; //firing threshold in V
  double i_offset = 1.6; //offsetCurrent in nA
  double da = 0.0; //adaptation increment
  double tau_a = 0.02; //adaptation time contant

};
