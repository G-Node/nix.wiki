#include <iostream>
#include <nix.hpp>
#include <time.h>
#include <stdlib.h>
#include <sstream>
#include <ctime>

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
   Return a number of spike_times which are, in this case, just random 
   times of a neuron firing with 100Hz :-)
 */
std::vector<double> create_spike_times(int count){
  double sampling_interval = 0.001;
  std::vector<double> times;
  srand (time(NULL));
  times.push_back(double(rand() % 10)*sampling_interval);
  if(count <= 1){
    return times;
  }
  for(int i = 1; i < count; i++){
    times.push_back(times[i] + double(rand() % 10)*sampling_interval);
  } 
  return times;
}

/**
   Little helper that creates a nix Representation of spike times which is
   a DataTag that has the spike positions stored in a DataArray 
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
  cerr << "I just stored " << count << " spike times." << endl;
  cerr << "It took me " << difftime(tend, tstart) <<" second(s)." << endl;
}
