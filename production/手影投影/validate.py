"""Independent buffer/trajectory checks, limited to the generated shadow pass."""
from pathlib import Path
from fractions import Fraction
import hashlib,json,sys
import av
import numpy as np
from scipy import ndimage
def triple(v):
    return np.percentile(v,[0,50,100]).round(4).tolist()
def run(video,coords,out):
    raw=np.genfromtxt(coords,names=True,delimiter=',')
    assert len(raw)==96 and np.array_equal(raw['frame'],np.arange(96))
    assert np.max(np.abs(raw['time']-(raw['frame']+.5)/24))<1e-7
    assert min(raw['nearest'])>0 and max(raw['farthest'])<820
    # Independent rigid link lengths in millimetres.
    joints=[k for k in raw.dtype.names if k.endswith('_mm')]
    assert len(joints)==16
    assert max(np.ptp(raw[j]) for j in joints)<1e-6
    assert max(np.abs(raw['forearm_mm']-212.))<1e-6
    assert min(raw['middle3_x']-raw['index3_x'])>80
    tracks={}
    for k in ('wrist','index3','middle3','thumb3','ring3','pinky3'):
        pos=np.column_stack((raw[k+'_x'],raw[k+'_y']))
        speed=np.linalg.norm(np.diff(pos,axis=0),axis=1)
        tracks[k]={'x':triple(pos[:,0]),'y':triple(pos[:,1]),'velocity':triple(speed)}
        assert max(speed)<24
    assert min(raw['all_b'])>1080 and min(raw['all_t'])>40
    assert min(raw['all_l'])>615 and max(raw['all_r'])<1905
    motion=hashlib.sha256()
    ranges=[]
    previous=None
    frameD=[]
    with av.open(str(video)) as c:
        assert len(c.streams)==1
        s=c.streams.video[0];cc=s.codec_context
        cc.thread_count=1
        assert cc.name=='ffv1' and cc.pix_fmt=='gray16le' and cc.color_range==2
        assert (cc.width,cc.height)==(1920,1080) and s.average_rate==24 and c.duration==4000000
        for i,f in enumerate(c.decode(s)):
            assert abs(f.pts*f.time_base-Fraction(i,24))<=Fraction(1,2000)
            assert not f.is_corrupt and f.format.name=='gray16le'
            p=f.planes[0]
            a=np.frombuffer(p,dtype='<u2').reshape(1080,p.line_size//2)[:,:1920]
            motion.update(np.ascontiguousarray(a))
            assert int(a.max())==65535 and not np.any(a[:,:600])
            ys=np.flatnonzero(a.any(axis=1));xs=np.flatnonzero(a.any(axis=0))
            assert ys[0]>24 and ys[-1]==1079 and xs[-1]<1900
            # A single connected palm and arm. A small projected aperture
            # between the folded fingers comes from the same opaque volumes.
            m=(a>32767).astype(np.uint8)
            kernel=np.ones((3,3),dtype=np.uint8)
            labels,n=ndimage.label(m,kernel)
            assert n==1,(i,'components',n)
            covered=np.count_nonzero(m)
            # The exterior is connected to the zero-coverage top left corner.
            n=ndimage.label(m==0,kernel,output=labels)
            areas=np.bincount(labels.ravel())
            areas[0]=areas[labels[0,0]]=0
            assert sum(areas>8)==1,(i,'apertures',areas)
            eye=int(areas.max())
            assert 160<eye<1800 and eye>areas.sum()*.95
            eye_x=np.nonzero(labels==areas.argmax())[1].mean()
            assert 45<eye_x-raw['thumb3_x'][i]<151
            del labels
            # Check the ears remain two separate silhouettes midway up,
            # and the arm remains a single continuous section by frame exit.
            sampler=round(max(raw['index3_y'][i],raw['middle3_y'][i])+45)
            ears=np.flatnonzero(np.diff(m[sampler]))
            assert len(ears)==4 and min(np.diff(ears))>10,(i,'ears',ears)
            bottom=np.flatnonzero(np.diff(m[-1]))
            assert len(bottom)==2 and bottom[1]-bottom[0]>120
            soft=int(np.count_nonzero((a>2000)&(a<63535)))
            assert soft>32000
            if previous is not None:
                frameD.append(float(np.abs(previous.astype(np.int32)-a).sum())/a.size/65535)
            previous=np.ascontiguousarray(a).copy()
            ranges.append([xs[0],xs[-1],ys[0],covered,eye,bottom[0],bottom[1],soft,ears[2]-ears[1]])
    assert len(ranges)==96
    assert min(frameD)>1e-5 and max(frameD)<.032
    arr=np.stack(ranges)
    result={'format':'FFV1 gray16le full-range','fps':24,'duration':4,'dimensions':[1920,1080],'frames':96,
       'joint_lengths_mm':{k:float(raw[k][0]) for k in joints},
       'centred_source_head_width':triple(raw['r']-raw['l']),
       'centred_source_head_height':triple(raw['b']-raw['t']),
       'feature_trajectories':tracks,'range_columns':'minimum median maximum',
       'motion_L1':triple(frameD),
       'coverage':{s:triple(arr[:,i]) for i,s in enumerate(
       ['first_nonzero_x','last_nonzero_x','first_nonzero_y','above_half_pixels','aperture_area','exit_l','exit_r','soft_pixels','ear_gap'])},
       'uncompressed_sha256':motion.hexdigest(),
       'sha256':hashlib.sha256(Path(video).read_bytes()).hexdigest()}
    Path(out).write_text(json.dumps(result,indent=2)+'\n')
    print('verified',result['frames'],result['fps'],result['format'],result['sha256'])
    print('coverage',result['coverage'])
if __name__=='__main__':run(*(sys.argv[1:] or ['occlusion.mkv','motion.csv','data.json']))
