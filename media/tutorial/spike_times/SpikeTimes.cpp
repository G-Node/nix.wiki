// Copyright © 2014 German Neuroinformatics Node (G-Node)
//
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted under the terms of the BSD License. See
// LICENSE file in the root of the Project.
//
// Author: Jan Grewe <jan.grewe@g-node.org>
//
//g++ -o spike_times SpikeTimes.cpp, LifModel.cpp -I/usr/local/include -L/usr/local/lib -lnix -std=c++11

#include <iostream>
#include <nix.hpp>
#include <time.h>
#include <stdlib.h>
#include <sstream>
#include <ctime>
#include "LifModel.hpp"

using namespace nix;
using namespace std;


/**
   Simply creates an hdf5 with the specified name. Overwrites any old content! 
 */
File create_file(const std::string &file_name){
  File file = nix::File::open(file_name, nix::FileMode::Overwrite);
  return file;
}

/**
 */
std::vector<double> create_spike_times(int steps){
  LifModel model;
  std::vector<double> voltage;
  std::vector<double> spikeTimes;
  model.next(voltage, spikeTimes, steps, 0.0);
  return spikeTimes;
}

/**
   Helper that creates a nix representation of spike times which is
   a DataTag that has the spike positions stored in a DataArray.
   Storing it this way offers the opportunity to link the positions to an 
   analog signal, say the recorded membrane potential.
   See analog_signal_spikes.cpp example.
 */
DataTag create_1d_spike_times(Block &block, const std::vector<double> &times,
				const std::string &name, const std::string &label, 
				const std::string &unit){
  DataTag spike_times;
  DataArray times_array;
  SetDimension dim;  
  
  times_array = block.createDataArray("times", "event_array");
  times_array.label(label);
  times_array.unit(unit);
  times_array.setData(times);

  dim = times_array.appendSetDimension();
  dim.labels(std::vector<std::string>{"trial 1"});
  
  spike_times = block.createDataTag(name, "spike_times", times_array);
  
  return spike_times;
}


int main(int args, char **argv)
{ 
  time_t tstart, tend;
  int count = 100000;
  if(args == 2){
    stringstream ( argv[1] ) >> count;
  }
  tstart = time(0);

  std::string file_name = "spike_times_example.h5";
  File file = create_file(file_name);
  Block block = file.createBlock("Recording", "recording");
  std::vector<double> spike_times = create_spike_times(count);
  DataTag times_tag = create_1d_spike_times(block, spike_times, "spike times", "time", "s");

  tend = time(0); 
  cerr << "NIX tutorial: spike times!" << endl;
  cerr << "I just simulated  " << count << " time steps in a LIF model." << endl;
  cerr << "Stored " << spike_times.size() << " spike times in one DataArray." << endl;
  cerr << "It took me " << difftime(tend, tstart) <<" second(s)." << endl;
}
