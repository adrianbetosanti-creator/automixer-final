#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "Acoustic.h"
#include "RhythmProfile.h"
#include <atomic>
inline bool analyseFile(juce::AudioFormatManager& formats,const juce::File& file,const std::atomic<bool>& cancel,acoustic::Result& result){
 std::unique_ptr<juce::AudioFormatReader> reader(formats.createReaderFor(file));
 if(!reader || reader->sampleRate<1000 || reader->sampleRate>384000 || reader->lengthInSamples<=0)return false;
 const int hop=int(std::round(reader->sampleRate/100));
 const auto window=std::min<juce::int64>(reader->lengthInSamples,juce::int64(reader->sampleRate*24));
 juce::AudioBuffer<float> buf(2,hop*100); std::vector<acoustic::Result> results;
 std::vector<std::vector<double>> profiles;
 for(double fraction:{0.15,0.5,0.8}){
  auto start=juce::int64((reader->lengthInSamples-window)*fraction);std::vector<double> rms,bands[3];double low[2]={},mid[2]={};
  double al=1-std::exp(-6.28318530718*150/reader->sampleRate),am=1-std::exp(-6.28318530718*1800/reader->sampleRate);
  for(juce::int64 pos=0;pos<window;){if(cancel.load())return false;int n=int(std::min<juce::int64>(buf.getNumSamples(),window-pos));buf.clear();if(!reader->read(&buf,0,n,start+pos,true,true))return false;
   for(int i=0;i+hop<=n;i+=hop){double sums[4]={};for(int ch=0;ch<2;++ch)for(int j=0;j<hop;++j){double x=buf.getSample(ch,i+j);low[ch]+=al*(x-low[ch]);mid[ch]+=am*(x-mid[ch]);double v[]={x,low[ch],mid[ch]-low[ch],x-mid[ch]};for(int k=0;k<4;++k)sums[k]+=v[k]*v[k];}rms.push_back(std::sqrt(sums[0]/(2*hop)));for(int k=0;k<3;++k)bands[k].push_back(std::sqrt(sums[k+1]/(2*hop)));}pos+=n;}
  auto r=acoustic::analyse(rms,reader->sampleRate/hop);if(r.bpm<=0)continue;double period=60*reader->sampleRate/hop/r.bpm;std::vector<double> fp;for(auto& band:bands){auto v=profile::fold(band,period);fp.insert(fp.end(),v.begin(),v.end());}r.phaseSeconds=std::fmod(r.phaseSeconds+start/reader->sampleRate,60/r.bpm);results.push_back(r);profiles.push_back(fp);
 }
 if(results.empty())return false;size_t best=0;for(size_t i=1;i<results.size();++i)if(results[i].confidence>results[best].confidence)best=i;result=results[best];result.rhythm=profiles[best];
 // Align other excerpts to the reference grid before averaging.
 int count=1;for(size_t i=0;i<results.size();++i){if(i==best||std::abs(results[i].bpm/result.bpm-1)>.04)continue;int shift=0;double top=-1;for(int k=0;k<32;++k){double dot=0;for(int b=0;b<3;++b)for(int j=0;j<32;++j)dot+=profiles[best][b*32+j]*profiles[i][b*32+(j+k)%32];if(dot>top){top=dot;shift=k;}}for(int b=0;b<3;++b)for(int j=0;j<32;++j)result.rhythm[b*32+j]+=profiles[i][b*32+(j+shift)%32];++count;}
 for(auto& v:result.rhythm)v/=count;return true;
}
