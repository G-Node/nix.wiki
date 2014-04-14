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
//g++ -o AnalogSignal AnalogSignal.cpp, LifModel.cpp -I/usr/local/include -L/usr/local/lib -lnix -std=c++11


#include <iostream>
#include <nix.hpp>
#include <time.h>
#include <stdlib.h>
#include <sstream>
#include <ctime>
#include <boost/optional.hpp>
#include "LifModel.hpp"

using namespace nix;
using namespace std;

void write_usage(){
  cerr << endl;
  cerr << "Example program showing how to store an analog signal in the nix data model." << endl;
  cerr << "The program writes 10s of simulated neuronal activity to analog_signal.h5 file." << endl;
  cerr << endl;
  cerr << "usage: AnalogSignal [-o] " << endl;
  cerr << "\t -o: writes the stored data as ascii to cout." << endl;
  cerr << "\nExample:" << endl;
  cerr << "\t./AnalogSignal -o > data.dat to run the program and put the stored data in data.dat" << endl;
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
   Creates an hdf5 file with the specified name. Overwrites any old content! 
 */
File create_file(const string &file_name){
  File file = nix::File::open(file_name, nix::FileMode::Overwrite);
  return file;
}

/**
   Does the simulation and returns the membrane voltage.
 */
vector<double> create_analog_signal(int steps, double stepsize){
  LifModel model;
  model.stepsize(stepsize);
  vector<double> voltage;
  vector<double> spikeTimes;
  model.next(voltage, spikeTimes, steps, 0.0);
  return voltage;
}

/**
   Helper function that creates a DataArray with appropriate dimension description.
 */
DataArray create_1d_analog_signal(Block &block, const vector<double> &signal,
				  const string &name, const string &value_label, 
				  const string &value_unit, const string &dim_label, 
				  const string &dim_unit, const double sampling_interval){
  DataArray signal_array;
  SampledDimension dim;  
  
  signal_array = block.createDataArray(name, "analog_signal");
  signal_array.label(value_label);
  signal_array.unit(value_unit);
  signal_array.setData(signal);

  dim = signal_array.appendSampledDimension(sampling_interval);
  dim.unit(dim_unit);
  dim.label(dim_label);
  return signal_array;
}

/**
   dumps data to cout
 */
void write_output(DataArray &array){
  vector<double> data;
  array.getData(data);
  bool has_data = array.hasData();
  boost::optional<string> values_unit = array.unit();
  boost::optional<string> values_label = array.label();

  SampledDimension dim;
  dim = array.getDimension(1);
  boost::optional<double> dim_offset = dim.offset();
  boost::optional<string> dim_unit = dim.unit();
  boost::optional<string> dim_label = dim.label();
  double sampling_interval = dim.samplingInterval();
  cerr << endl;
  cerr << "Dumping stored data to cout! " << endl;
  cerr << "\tGot data array with id: " << array.id() << endl;
  cerr << "\tThat contains " << data.size() << " data points" << endl;
  cerr << endl;
  cerr << "\tDimension 1 is a sampled dimension with sampling interval: " << sampling_interval << endl;
  cerr << "\tDimension offset: " << (dim_offset ?  *dim_offset : 0.0) << endl; 
  cerr << "\tDimension unit: " <<  (dim_unit ? *dim_unit : "none") << endl;

  cout << "#" << (dim_label ? *dim_label:"") << " " << (dim_unit? *dim_unit:"") << "\t " << (values_label? *values_label:"") << " " << (values_unit? *values_unit:"") << endl;
  for (size_t i = 0; i < data.size(); i ++){
    cout << (i * sampling_interval) << "\t" << data[i] << endl;
  }
}


int main(int args, char **argv)
{ 
  time_t tstart, tend;
  int count = 100000;
  bool with_output = false;
  double stepsize = 0.0005;

  if(args > 1){
    read_args(args, argv, with_output);
  } 
    
  tstart = time(0);
  string file_name = "analog_signal.h5";
  File file = create_file(file_name);
  Block block = file.createBlock("Recording", "recording");
  vector<double> voltage  = create_analog_signal(count, stepsize);
  DataArray signal_array = create_1d_analog_signal(block, voltage, "membrane voltage", "voltage", "V", "time", "s", stepsize);
  tend = time(0); 

  cerr << "NIX tutorial: AnalogSignal - storing single simulated membrane potential!" << endl;
  cerr << "I just simulated  " << count << " time steps in a LIF model." << endl;
  cerr << "Stored " << voltage.size() << " analog values in one DataArray." << endl;
  cerr << "It took me " << difftime(tend, tstart) <<" second(s)." << endl;
  
  if (with_output){
    write_output(signal_array);
  }
  cerr << "...done!" << endl;
  return 0;
}
