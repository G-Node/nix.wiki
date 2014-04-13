// Copyright © 2014 German Neuroinformatics Node (G-Node)
//
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted under the terms of the BSD License. See
// LICENSE file in the root of the Project.
//
// Author: Jan Grewe <jan.grewe@g-node.org>

#include "LifModel.hpp"

LifModel::LifModel(){};
LifModel::~LifModel(){};

  
void LifModel::stepsize(const double stepsize){
  this->dt = stepsize;
}


double LifModel::stepsize() const{
  return this->dt;
}


void LifModel::noise(const double D) {
  this->D = D;
}


double LifModel::noise() const{
  return this->D;
}


void LifModel::offset(const double offset) {
  this->i_offset = offset;
}


double LifModel::offset() const{
  return this->i_offset;
}

/**
   euler solution of the membrane equation with adaptation current and noise
*/
void LifModel::lif(const double stim, const double n){
  this->i_a -= this->i_a - this->dt/this->tau_a * (this->i_a); //adaptation current
  this->v += this->dt * ( -this->v + stim + n + this->i_offset - this->i_a)/this->tau; 
}

/**
   working horse which delegates to the euler and gets the spike times
*/
void LifModel::next(std::vector<double> &voltage, std::vector<double> &spikeTimes, const double stimulus){
  double noise = this->D * (double(rand() % 10000) - 5000.0)/10000;
  lif(stimulus, noise);
  voltage.push_back(this->v);
  this->t += this->dt;
  if ( this->v > this->v_t ){
    this->v = this->v_r;
    voltage[voltage.size()-1] = 2.0;
    spikeTimes.push_back(this->t);
    this->i_a += this->da;
  }
}

/**
   lif simulation with constant stimulus.
*/
void LifModel::next(std::vector<double> &voltage, std::vector<double> &spikeTimes, const int steps, double stimulus){
  for(int i = 0; i < steps;  i++) {
    next( voltage, spikeTimes, stimulus );
  }
}

/**
   lif simulation with a predefined stimulus trace.
*/
void LifModel::next(std::vector<double> &voltage, std::vector<double> &spikeTimes, std::vector<double> &stimulus){
  for (size_t i = 0; i < stimulus.size(); i++){
    next(voltage, spikeTimes, stimulus[i]);
  }
}

