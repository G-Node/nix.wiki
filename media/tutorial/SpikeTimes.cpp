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
//g++ -o SpikeTimes SpikeTimes.cpp, LifModel.cpp -I/usr/local/include -L/usr/local/lib -lnix -std=c++11

#include <iostream>
#include <nix.hpp>
#include <time.h>
#include <stdlib.h>
#include <sstream>
#include <ctime>
#include "LifModel.hpp"

using namespace nix;
using namespace std;

void write_usage(){
  cerr << endl;
  cerr << "Example program showing how to store spike times in the nix data model." << endl;
  cerr << "The program simulates 10s of neuronal activity and writes the spike times to spike_times.h5" << endl;
  cerr << endl;
  cerr << "usage: SpikeTimes [-o] " << endl;
  cerr << "\t -o: writes the stored data as ascii to cout." << endl;
  cerr << "\nExample:" << endl;
  cerr << "\t./SpikeTimes -o > data.dat to run the program and put the stored data in data.dat" << endl;
  cerr << endl;
  exit(0);
}

void read_args(int args, char **argv, bool &with_output){
  string arg(argv[1]);
  with_output = (arg == "-o");
  if (with_output){
    return;
  }
  else{
    write_usage();
  }
}

/**
   Creates an hdf5 with the specified name. Overwrites any old content! 
 */
File create_file(const string &file_name){
  File file = nix::File::open(file_name, nix::FileMode::Overwrite);
  return file;
}

/**
   Does the simulation and return the spike times.
 */
vector<double> create_spike_times(int steps){
  LifModel model;
  vector<double> voltage;
  vector<double> spikeTimes;
  model.next(voltage, spikeTimes, steps, 0.0);
  return spikeTimes;
}

/**
   Helper that creates a nix representation of spike times which is
   a MultiTag that has the spike positions stored in a DataArray.
   Storing it this way offers the opportunity to link the positions to an 
   analog signal, say the recorded membrane potential.
   See analog_signal_spikes.cpp example.
 */
MultiTag create_1d_spike_times(Block &block, const vector<double> &times,
				const string &name, const string &label, 
				const string &unit){
  MultiTag spike_times;
  DataArray times_array;
  SetDimension dim;  
  
  times_array = block.createDataArray("times", "event_array");
  times_array.label(label);
  times_array.unit(unit);
  times_array.setData(times);

  dim = times_array.appendSetDimension();
  dim.labels(vector<string>{"trial 1"});
  
  spike_times = block.createMultiTag(name, "spike_times", times_array);
  
  return spike_times;
}

/**
   dumps data to cout
 */
void write_output(const MultiTag &tag){
  DataArray array = tag.positions();
  vector<double> data;
  array.getData(data);
  bool has_data = array.hasData();
  boost::optional<string> values_unit = array.unit();
  boost::optional<string> values_label = array.label();

  cerr << endl;
  cerr << "Dumping stored data to cout! " << endl;
  cerr << "\tGot multi-tag: " << tag << endl;
  cerr << "\tSpike times are stored in a DataArray with id: " << array.id();
  cerr << "\tThis contains " << data.size() << " data points, i.e. spike times" << endl;
  cerr << endl;

  cout << "#" << tag.type() << endl;
  cout << "#" << (values_label? *values_label:"") << " [" << (values_unit? *values_unit:"") << "]" << endl;
  for (size_t i = 0; i < data.size(); i ++){
    cout << data[i] << endl;
  }
}

int main(int args, char **argv)
{ 
  time_t tstart, tend;
  int count = 100000;
  double stepsize = 0.0005;
  bool with_output = false;
  
  if(args > 1){
    read_args(args, argv, with_output);
  } 
  
  tstart = time(0);
  string file_name = "spike_times.h5";
  File file = create_file(file_name);
  Block block = file.createBlock("Recording", "recording");
  vector<double> spike_times = create_spike_times(count);
  MultiTag times_tag = create_1d_spike_times(block, spike_times, "spike times", "time", "s");
  tend = time(0); 

  cerr << "NIX tutorial: spike times!" << endl;
  cerr << "I just simulated  " << count << " time steps in a LIF model." << endl;
  cerr << "Stored " << spike_times.size() << " spike times in one DataArray." << endl;
  cerr << "It took me " << difftime(tend, tstart) <<" second(s)." << endl;

  if (with_output){
    write_output(times_tag);
  }
  cerr << "... done!" << endl;
  return 0;
}
