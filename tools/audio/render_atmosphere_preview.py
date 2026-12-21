"""Audition mix of the sample's authored cue timeline; not a device recording."""
from pathlib import Path
import subprocess
import wave
import numpy as np
ROOT=Path(__file__).resolve().parents[2]
RATE=32000
def read(path):
 data=subprocess.run(['ffmpeg','-v','error','-i',str(path),'-ar',str(RATE),'-ac','2','-f','f32le','-'],check=True,stdout=subprocess.PIPE).stdout
 return np.frombuffer(data,dtype='<f4').reshape(-1,2)
def main():
 source=ROOT/'asset_library/production/swamp-atmosphere-20261221'
 output=ROOT/'output/swamp-atmosphere-20261221';output.mkdir(parents=True,exist_ok=True)
 count=38*RATE;mix=np.zeros((count,2),dtype=np.float64)
 cues=[(0,8,'peace'),(8,22,'rush'),(22,31,'tension'),(31,38,'peace')]
 for start,end,name in cues:
  data=read(source/('sample-swamp-'+name+'.ogg'))
  length=min(count-start*RATE,int((end-start+.75)*RATE));t=np.arange(length)/RATE
  env=np.minimum(t/.75,1)
  env*=np.where(t<end-start,1,np.maximum(0,1-(t-(end-start))/.75))
  mix[start*RATE:start*RATE+length]+=data[np.arange(length)%len(data)]*env[:,None]*.65
 birds=read(source/'sample-swamp-birds.wav')
 for start,end in [(0,22),(32,38)]:mix[start*RATE:end*RATE]+=birds[np.arange((end-start)*RATE)%len(birds)]*.5
 for start,name in [(1.4,'snore'),(8,'flutter'),(20,'creak'),(22.8,'creak'),(25,'stomp'),(26.1,'squeak'),(32,'relief')]:
  data=read(source/('sample-swamp-'+name+'.wav'));offset=round(start*RATE);n=min(len(data),count-offset);mix[offset:offset+n]+=data[:n]*.6
 assert np.max(np.abs(mix))<.99
 with wave.open(str(output/'sample-mix.wav'),'wb') as f:
  f.setparams((2,2,RATE,0,'NONE','not compressed'));f.writeframes(np.round(mix*32767).astype('<i2').tobytes())
 subprocess.run(['ffmpeg','-v','error','-y','-i',str(output/'sample-mix.wav'),'-c:a','aac','-b:a','160k',str(output/'sample-mix.m4a')],check=True)
 print('PASS 38-second original cue-timeline audition mix')
if __name__=='__main__':main()
