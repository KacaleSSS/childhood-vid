// A right hand from behind, with a disk source casting onto the flat plaster.
// All coordinates are mm. Right-handed camera space: x right, y down, z toward
// the plaster. The fixed wall is z=0. No camera-facing billboard or stored mask.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <fstream>
#include <vector>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <string>
#include <iomanip>
using namespace std;
constexpr int W=1920,H=1080,N=64;
constexpr double pi=3.141592653589793;
double dtor(double a){return a*(pi/180.);}
double sq(double a){return a*a;}
struct V {
    double x=0,y=0,z=0;
    V operator+(V v)const{return {x+v.x,y+v.y,z+v.z};}
    V operator-(V v)const{return {x-v.x,y-v.y,z-v.z};}
    V operator*(double s)const{return {x*s,y*s,z*s};}
    V operator/(double s)const{return *this*(1./s);}
};
double dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
double len(V v){return sqrt(dot(v,v));}
V unit(V v){return v/len(v);}
V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-b.z*a.x,a.x*b.y-b.x*a.y};}
struct Basis {
    V i{1,0,0},j{0,1,0},k{0,0,1};
    V operator*(V v)const{return i*v.x+j*v.y+k*v.z;}
    Basis operator*(Basis b)const{return {*this*b.i,*this*b.j,*this*b.k};}
};
Basis rx(double a){double c=cos(dtor(a)),s=sin(dtor(a));return {{1,0,0},{0,c,s},{0,-s,c}};}
Basis ry(double a){double c=cos(dtor(a)),s=sin(dtor(a));return {{c,0,-s},{0,1,0},{s,0,c}};}
Basis rz(double a){double c=cos(dtor(a)),s=sin(dtor(a));return {{c,s,0},{-s,c,0},{0,0,1}};}
struct Ellipsoid{V p,u,v,w;};
Ellipsoid bead(V p,Basis b,V r){return {p,b.i*r.x,b.j*r.y,b.k*r.z};}
struct XY {double x,y;};
constexpr V lamp{74,101,-820};
constexpr double radius=17.5;
static double ox=1110,oy=418,zoom=2.74;
static XY project(V p,V source=lamp){
    V hit=source+(p-source)*(-source.z/(p.z-source.z));
    return {ox+zoom*hit.x,oy+zoom*hit.y};
}
struct Body{
    vector<Ellipsoid> parts;
    vector<vector<int>> hulls;
    int add(Ellipsoid e){parts.push_back(e);return (int)parts.size()-1;}
    void hull(initializer_list<int> h){hulls.emplace_back(h);}
    V wrist,elbow;
    array<array<V,4>,5> fingers;
    int forearm_at=0;
    double roll=0;
};
const V wrist0{0,57,-2};
const Basis rest=rz(-19.9)*ry(-60.2);
const V arm=unit(V{.58,.67,-.46});
const V wristRest=lamp*(220./820.)+rest*wrist0;
constexpr double forearm=212;
const V fixedElbow=wristRest+arm*forearm;
double pulse(double t,double a,double width){return exp(-.5*sq((t-a)/width));}
Body pose(double t){
    auto beat=[t](double c,double w){return pulse(t,c,w);};
    double breath=sin(2*pi*(.325*t-.08))+.09*sin(2*pi*1.14*t-.26);
    double tic=sin(2*pi*2.21*t-.41)+.42*sin(2*pi*4.78*t+.59);
    double left=beat(.45,.104)-.42*beat(.71,.11)+.56*beat(2.04,.15)+.34*beat(3.29,.12);
    double right=beat(.83,.102)-.52*beat(1.08,.13)+.44*beat(2.34,.16)+.33*beat(3.45,.13);
    double nod=beat(1.54,.20)-.21*beat(1.96,.17);
    double wave=beat(2.645,.14)-.44*beat(2.985,.115)+.79*beat(3.265,.127)-.22*beat(3.56,.145);
    double nibble=beat(.71,.088)+.82*beat(1.004,.085)+.58*beat(2.10,.08)+.89*beat(3.825,.18);
    double settle=beat(3.98,.254);
    Body b;
    V lateral=unit(V{arm.y,-arm.x,0});
    V recede=unit(cross(lateral,arm));
    V offset=lateral*(2.0*breath-3.8*wave-3.6*nod+.145*tic-1.55*settle)
            +recede*(1.3*breath+3.2*nod+1.17*wave+.10*tic+3.1*settle);
    b.elbow=fixedElbow;
    b.wrist=fixedElbow+unit(wristRest+offset-fixedElbow)*forearm;
    b.roll=-19.9+.59*breath+.10*tic-8.10*nod-7.35*wave-2.83*settle;
    Basis frame=rz(b.roll)*ry(-60.2+1.15*breath-3.95*nod+1.82*wave)*rx(-1.55*nod+1.76*wave+.19*breath);
    auto world=[&](V local){return b.wrist+frame*(local-wrist0);};
    auto local=[&](V p,V r){return b.add(bead(world(p),frame,r));};
    // Distinct carpal, thenar, metacarpal and hypothenar volumes. The palm
    // faces the wall. The thumb is on the model's radial (negative x) side.
    int wrist=local(wrist0,{22.2,12.4,15.4});
    int palm=local({0,15,-1.2},{30,30,14.4});
    int carpal=local({1,38,0},{24,22,15.4});
    int thenar=local({-16,26,8},{15,22,11.5});
    int heel=local({21,18,-.6},{13.8,23,15.5});
    int edge=local({21,2,-.7},{12.4,17.2,14.1});
    int arch=local({-5,-4,0},{28,14,13.2});
    b.hull({wrist,carpal,palm,heel,edge,arch});
    b.hull({wrist,thenar,carpal,palm});
    array<int,4> base;
    array<V,4> mcp={V{-23.3,-15,-2},V{-6.5,-19.7,-4},V{10.35,-15,-2},V{25,-8,1}};
    // MCP abduction is independent of flexion. PIP and DIP rotate around
    // the lateral axes inherited from the preceding phalanx. Nominal lengths
    // end at the centre of the distal pulp, not at the tip of the fingernail.
    auto digit=[&](int i,double spread,double flex,double curl,double tip,
                   array<double,3> length,array<double,4> widths){
        V joint=mcp[i];int prev=local(joint,{widths[0],10.5,widths[0]+.85});
        b.fingers[i][0]=world(joint);base[i]=prev;
        Basis A=ry(i==2?-6.9:i==3?-21.:0.)*rz(spread)*rx(-flex);
        const array<double,3> flexAt={0,curl,tip};
        for(int j=0;j<3;j++){
            A=A*rx(-flexAt[j]);
            V dir=A*V{0,-1,0};
            double r=widths[j+1];
            double pad=.49*(r+widths[j]);
            // Pulp sits on the palmar side. The bone axis stays at the
            // fulcrum so the computed phalangeal lengths are constant.
            int mid=b.add(bead(world(joint+dir*(length[j]*.52)+A.k*(.52+(j==2?.65:0))),
                       frame*A,{pad,length[j]*.355,pad+.28}));
            joint=joint+dir*length[j];
            int end=b.add(bead(world(joint),frame*A,{r,r+(j==2?.71:.30),r*.98}));
            b.hull({prev,mid,end});
            b.fingers[i][j+1]=world(joint);prev=end;
        }
    };
    digit(0,-12.9-2.6*left,-13.0+8.6*left+1.18*nod+.74*wave,3.3+6.21*left,1.7+2.78*left,
          {30.4,18.6,11.6},{8.1,7.11,6.10,5.72});
    digit(1,21.0+2*right,-24.4+7.43*right+.75*wave-.82*nod,3.8+4.9*right,2.4+3.15*right,
          {33.6,20.9,12.8},{8.55,7.63,6.44,6.05});
    digit(2,-1.2,66.2-1.4*nibble,29.1+1.64*nibble,15.2+1.12*nibble,
          {30.6,18.8,12.1},{8.1,7.38,6.45,5.87});
    digit(3,-.25,79.5+1.3*nibble,20.0+1.75*nibble,10.3+1.5*nibble,
          {24.6,14.0,10.85},{7.6,6.58,5.75,5.28});
    b.hull({base[0],base[1],base[2],base[3],arch,palm,edge});
    b.hull({thenar,base[0],palm});
    // Opposed thumb. The two small flexions make the rabbit's chin move.
    V joint{-16,36,9};
    int thumbBase=local(joint,{12,12,10});
    b.fingers[4][0]=world(joint);
    b.hull({thumbBase,thenar,carpal});
    int prev=thumbBase;
    V dirs[3]={{-10.7,-21.1,14.3},{-3.6,-20.2,9.4},{1.2,-12.9,10.5}};
    double lengths[3]={27.65,22.6,16.61},rw[3]={10.45,8.42,7.64};
    for(int j=0;j<3;j++){
        V dir=unit(rx((j==0?4.5:j==1?5.0:6.3)*nibble)*dirs[j]);
        joint=joint+dir*lengths[j];
        double w=rw[j];
        int end=local(joint,{w,w+.45,w});
        b.hull({prev,end});
        if(j==0)b.hull({thenar,thumbBase,end});
        b.fingers[4][j+1]=world(joint);
        prev=end;
    }
    b.forearm_at=(int)b.hulls.size();
    // The wrist pivot is shared. The ulna/radius direction reaches the
    // locked elbow outside the frame rather than a free-floating mask.
    V axis=unit(b.elbow-b.wrist);
    V carried=unit(frame.i-axis*dot(axis,frame.i));
    V side=cross(carried,axis);
    prev=wrist;
    struct ArmRing{double f,a,b,twist;};
    for(ArmRing r:{ArmRing{.081,22.5,15.4,2},ArmRing{.23,23.8,18.2,5.2},
               ArmRing{.43,27.3,22.5,8.0},ArmRing{.65,31.1,26.2,13},
               ArmRing{.82,31.6,26.5,18},ArmRing{1,29.2,26.3,21.5}}){
        Basis ring{carried,axis,side};
        ring=ring*ry(r.twist);
        int cur=b.add(bead(b.wrist+axis*(forearm*r.f),ring,{r.a,13.5,r.b}));
        b.hull({prev,cur});prev=cur;
    }
    return b;
}

// Perspective is performed before silhouette union. The tangent cone from
// the source to each 3D ellipsoid cuts the wall in an ellipse. Convex hulls
// commute with projection on the positive half-space.
using Ring=array<XY,N>;
array<XY,N> circle;
Ring cast(const Ellipsoid& e,V L){
    V p=e.p-L;
    V x{e.u.x,e.v.x,e.w.x},y{e.u.y,e.v.y,e.w.y},z{e.u.z,e.v.z,e.w.z};
    double div=p.z*p.z-dot(z,z);
    if(div<1 || e.p.z+len(z)>=0)throw runtime_error("invalid occluder depth");
    double cx=(p.x*p.z-dot(x,z))/div,cy=(p.y*p.z-dot(y,z))/div;
    double a11=sqrt(cx*cx+(dot(x,x)-p.x*p.x)/div);
    double a21=(cx*cy+(dot(x,y)-p.x*p.y)/div)/a11;
    double a22=sqrt(cy*cy+(dot(y,y)-p.y*p.y)/div-a21*a21);
    double scale=-L.z*zoom;
    XY c{ox+(L.x-L.z*cx)*zoom,oy+(L.y-L.z*cy)*zoom};
    Ring r;
    for(int i=0;i<N;i++){
        XY d=circle[i];r[i]={c.x+scale*a11*d.x,c.y+scale*(a21*d.x+a22*d.y)};
    }
    return r;
}
double turn(XY o,XY a,XY b){return (a.x-o.x)*(b.y-o.y)-(a.y-o.y)*(b.x-o.x);}
struct Poly{
    vector<XY> points,edges;
    Poly(){points.reserve(N*8);edges.reserve(N*8+1);}
    void build(const vector<Ring>& beads,const vector<int>& ids){
        points.clear();edges.clear();
        for(int id:ids){auto& q=beads[id];points.insert(points.end(),q.begin(),q.end());}
        sort(points.begin(),points.end(),[](XY a,XY b){return a.x<b.x || (a.x==b.x&&a.y<b.y);});
        int m=0;
        for(auto p:points){
            while(m>=2&&turn(edges[m-2],edges[m-1],p)<=0){edges.pop_back();m--;}
            edges.push_back(p);m++;
        }
        int mid=m+1;
        for(int i=int(points.size())-2;i>=0;i--){
            XY p=points[i];
            while(m>=mid&&turn(edges[m-2],edges[m-1],p)<=0){edges.pop_back();m--;}
            edges.push_back(p);m++;
        }
    }
};
struct Bounds{
    double left=1.e6,right=-1.e6,top=1.e6,bottom=-1.e6;
    void grow(XY p){left=min(left,p.x);right=max(right,p.x);top=min(top,p.y);bottom=max(bottom,p.y);}
};
constexpr int one=4096;
struct Span{int l,r;};
struct Raster{
    vector<Ring> beads;
    Poly poly;
    array<vector<Span>,H> span;
    vector<int> accum;
    vector<uint16_t> pixels;
    int rays=0;
    Raster():accum((W+2)*H),pixels(W*H){
        for(auto &a:span)a.reserve(32);
    }
    void clear(){fill(accum.begin(),accum.end(),0);rays=0;}
    void section(double offset){
        double left[H],right[H];
        auto& path=poly.edges;
        int first=H,last=0;
        for(int i=1;i<(int)path.size();i++){
            XY p=path[i-1],q=path[i];
            if(p.y==q.y)continue;
            bool ascending=q.y>p.y;
            if(!ascending)swap(p,q);
            int a=max(0,int(ceil(p.y-offset))),b=min(H,int(ceil(q.y-offset)));
            if(b<=a)continue;
            double s=(q.x-p.x)/(q.y-p.y);
            double x=p.x+(a+offset-p.y)*s;
            double *side=ascending?right:left;
            for(int y=a;y<b;y++){side[y]=x;x+=s;}
            first=min(first,a);last=max(last,b);
        }
        for(int y=first;y<last;y++){
            int l=std::clamp(int(left[y]*one+.5),0,W*one);
            int r=std::clamp(int(right[y]*one+.5),0,W*one);
            if(r>l)span[y].push_back({l,r});
        }
    }
    void castRay(const Body& actor,V light,double offset){
        beads.clear();for(auto &e:actor.parts)beads.push_back(cast(e,light));
        for(auto &link:actor.hulls){poly.build(beads,link);section(offset);}
        for(int y=0;y<H;y++){
            auto& row=span[y];
            if(row.empty())continue;
            sort(row.begin(),row.end(),[](Span a,Span b){return a.l<b.l;});
            int *d=&accum[y*(W+2)];
            auto write=[d](int l,int r){
                d[l/one]+=one-(l%one);d[l/one+1]+=l%one;
                d[r/one]-=one-(r%one);d[r/one+1]-=r%one;
            };
            int l=row[0].l,r=row[0].r;
            for(int i=1;i<(int)row.size();i++){
                auto s=row[i];
                if(s.l<=r)r=max(r,s.r);
                else{write(l,r);l=s.l;r=s.r;}
            }
            write(l,r);row.clear();
        }
        ++rays;
    }
    void resolve(){
        int peak=rays*one;
        for(int y=0;y<H;y++){
            int *s=&accum[y*(W+2)];
            int total=0;
            for(int x=0;x<W;x++){
                total+=s[x];
                if(total<0||total>peak)throw runtime_error("ray union out of bounds");
                pixels[y*W+x]=(uint64_t(total)*65535+peak/2)/peak;
            }
            if(total+s[W]+s[W+1]!=0)throw runtime_error("scan line not closed");
        }
        if(fwrite(pixels.data(),sizeof(uint16_t),pixels.size(),stdout)!=pixels.size())
           throw runtime_error("raw output stream closed");
    }
};
// Geometric probes do not inspect a final picture. All projected coordinates
// use the centre of the bulb at the middle of the open shutter.
void logPose(ofstream& out,int frame,double t,const Body& b){
    Bounds hand,all;
    double near=1.e8,far=0;
    for(int i=0;i<(int)b.hulls.size();i++){
        for(int idx:b.hulls[i]){
            auto& e=b.parts[idx];
            double dz=len(V{e.u.z,e.v.z,e.w.z});
            near=min(near,-e.p.z-dz);far=max(far,-e.p.z+dz);
            for(auto p:cast(e,lamp)){if(i<b.forearm_at)hand.grow(p);all.grow(p);}
        }
    }
    out<<frame<<','<<t<<','<<hand.left<<','<<hand.top<<','<<hand.right<<','<<hand.bottom<<','
       <<all.left<<','<<all.top<<','<<all.right<<','<<all.bottom<<','<<near<<','<<far<<','
       <<len(b.elbow-b.wrist)<<','<<b.roll;
    auto pt=[&](V p){XY q=project(p);out<<','<<q.x<<','<<q.y;};
    pt(b.wrist);pt(b.elbow);
    for(auto& f:b.fingers){
        for(auto p:f)pt(p);
        for(int j=0;j<3;j++)out<<','<<len(f[j+1]-f[j]);
    }
    out<<'\n';
}
int main(int argc,char **argv){
    int lights=512,shutter=13,nframes=96,start=0;
    bool statsOnly=false;
    string csv="motion.csv";
    for(int i=1;i<argc;i++){
        auto opt=string(argv[i]);
        auto next=[&]()->string{
            if(++i>=argc)throw runtime_error("missing option value");return argv[i];
        };
        if(opt=="--position"){ox=stod(next());oy=stod(next());}
        else if(opt=="--scale")zoom*=stod(next());
        else if(opt=="--lights")lights=stoi(next());
        else if(opt=="--shutter")shutter=stoi(next());
        else if(opt=="--start")start=stoi(next());
        else if(opt=="--frames")nframes=stoi(next());
        else if(opt=="--csv")csv=next();
        else if(opt=="--stats")statsOnly=true;
        else throw runtime_error("unknown argument: "+opt);
    }
    if(lights<1||lights>2048||shutter<1||shutter>32||zoom<=0||start<0||nframes<1||start+nframes>96)
       throw runtime_error("invalid range");
    ofstream out(csv);
    if(!out)throw runtime_error("could not open geometry log");
    out<<setprecision(8)<<fixed<<"frame,time,l,t,r,b,all_l,all_t,all_r,all_b,nearest,farthest,forearm_mm,roll,wrist_x,wrist_y,elbow_x,elbow_y";
    for(string name:{"index","middle","ring","pinky","thumb"}){
        for(int i=0;i<4;i++)out<<','<<name<<i<<"_x,"<<name<<i<<"_y";
        for(int j=0;j<3;j++)out<<','<<name<<j<<"_mm";
    }
    out<<'\n';
    for(int i=0;i<N;i++)circle[i]={cos(i*2*pi/N),sin(i*2*pi/N)};
    Raster raster;
    for(int frame=start;frame<start+nframes;frame++){
        double t=(frame+.5)/24;
        logPose(out,frame,t,pose(t));
        if(statsOnly)continue;
        raster.clear();
        for(int k=0;k<shutter;k++){
            // A 180-degree shutter, 24 exposures per second. Keep samples
            // fixed in their own strata to avoid frame noise.
            Body body=pose(t+((k+.5)/shutter-.5)/48.);
            for(int j=0;j<lights;j++){
                double angle=2*pi*fmod(j*.61803398875+k*.39970113343,1.);
                double d=radius*sqrt((j+(k+.5)/shutter)/lights);
                V source=lamp+V{cos(angle)*d,sin(angle)*d,0};
                double yoffset=fmod(.5+j*.4142135623731+k*.2360679775,1.);
                raster.castRay(body,source,yoffset);
            }
        }
        raster.resolve();
        if(frame%8==7){cerr<<"projected "<<(frame+1)<<" frames\n";out.flush();}
    }
    if(fflush(stdout)!=0)return 4;
}
