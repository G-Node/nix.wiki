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
//g++ -o AnalogSignalSpikes AnalogSignalSpikes.cpp, LifModel.cpp -I/usr/local/include -L/usr/local/lib -lnix -std=c++11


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
    cerr << "Example program showing how to store an analog signal + events in this signal in the nix data model." << endl;
    cerr << "The program writes 10s of simulated neuronal activity (membrane potential plus spikes) to analog_signal_spikes.h5 file." << endl;
    cerr << endl;
    cerr << "usage: AnalogSignalSpikes [-o] " << endl;
    cerr << "\t -o: writes the stored data as ascii to cout." << endl;
    cerr << "\nExample:" << endl;
    cerr << "\t./AnalogSignalSpikes -o > data.dat to run the program and put the stored data in data.dat" << endl;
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
File create_file(const std::string &file_name){
    File file = nix::File::open(file_name, nix::FileMode::Overwrite);
    return file;
}

/**
   Do the simulation and return the membrane voltage and the spike times in the vectors.
 */
void create_analog_signal_and_spikes(int steps, double stepsize, std::vector<double> &voltage, std::vector<double> &spike_times){
    LifModel model;
    model.stepsize(stepsize);
    model.next(voltage, spike_times, steps, 0.0);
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

/**
   Helper function that creates a dataArray that contains the passed signal.
 */
DataArray create_1d_analog_signal(Block &block, const std::vector<double> &signal,
				  const std::string &name, const std::string &value_label, 
				  const std::string &value_unit, const std::string &dim_label, 
				  const std::string &dim_unit, const double sampling_interval){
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
void write_output(DataTag &tag){
    DataArray times = tag.positions();
    vector<double> spike_data;
    times.getData(spike_data);
    boost::optional<string> values_unit = times.unit();
    boost::optional<string> values_label = times.label();

    cerr << endl;
    cerr << "Dumping stored spike data to cout! " << endl;
    cerr << "\tGot data tag: " << tag << endl;
    cerr << "\tSpike times are stored in a DataArray with id: " << times.id();
    cerr << "\tThis contains " << spike_data.size() << " data points, i.e. spike times" << endl;
    cerr << endl;
    
    cout << "#" << tag.type() << endl;
    cout << "#" << (values_label? *values_label:"") << " [" << (values_unit? *values_unit:"") << "]" << endl;
    for (size_t i = 0; i < spike_data.size(); i ++){
	cout << spike_data[i] << endl;
    }

    std::vector<DataArray> arrays = tag.references();
    DataArray array = arrays[0]; 
    vector<double> data;
    array.getData(data);
    bool has_data = array.hasData();
    values_unit = array.unit();
    values_label = array.label();

    SampledDimension dim;
    dim = array.getDimension(1);
    boost::optional<double> dim_offset = dim.offset();
    boost::optional<string> dim_unit = dim.unit();
    boost::optional<string> dim_label = dim.label();
    double sampling_interval = dim.samplingInterval();
    cerr << endl;
    cerr << "Dumping stored analog data to cout! " << endl;
    cerr << "\tGot data array with id: " << array.id() << endl;
    cerr << "\tThat contains " << data.size() << " data points" << endl;
    cerr << endl;
    cerr << "\tDimension 1 is a sampled dimension with sampling interval: " << sampling_interval << endl;
    cerr << "\tDimension offset: " << (dim_offset ?  *dim_offset : 0.0) << endl; 
    cerr << "\tDimension unit: " <<  (dim_unit ? *dim_unit : "none") << endl;

    cout << endl << endl;
    cout << "#" << array.type() << endl;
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
    std::vector<double> voltage;
    std::vector<double> spike_times;
   
    tstart = time(0);
    std::string file_name = "analog_signal_example.h5";
    File file = create_file(file_name);
    Block block = file.createBlock("Recording", "recording");
    create_analog_signal_and_spikes(count, stepsize, voltage, spike_times);
    // store the ananlog signal in a dataArray
    DataArray signal_array = create_1d_analog_signal(block, voltage, "membrane voltage", "voltage", "V", "time", "s", stepsize);
    // store the spike times in a dataTag
    DataTag times_tag = create_1d_spike_times(block, spike_times, "spike times", "time", "s");
    //link both by setting the signal array as reference for the dataTag
    times_tag.addReference(signal_array);
    tend = time(0); 
  
    cerr << "NIX tutorial: AnalogSignalSpikes - storing single simulated membrane potential plus the spikes detected in it!" << endl;
    cerr << "I just simulated  " << count << " time steps in a LIF model." << endl;
    cerr << "Stored " << voltage.size() << " analog values in one DataArray." << endl;
    cerr << "Stored " << spike_times.size() << " spike times in one DataTag." << endl;
    cerr << "It took me " << difftime(tend, tstart) <<" second(s)." << endl;
  
    if (with_output){
	write_output(times_tag);
    }
    cerr << "...done!" << endl;
    return 0;
}
