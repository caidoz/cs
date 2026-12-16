// Included in FograCombat: reuse the native CMF laser strip, never stretch the sphere.
struct Beam {bool active=false;float left=0,top=0,width=0,zoom=1;int image=0,sx=0,sy=0,w=0,h=0,flip=0,blend=0,alpha=32;};
Beam laserStrip(const Sprite& body,int cmf,float z){
 Beam out;const short* hit=cmd_m_crash[cmf]+body.motion*8;
 if(hit[6]<=0||hit[7]<=0)return out;
 std::vector<int> neutral;
 const int count=cmd_m_cnt[cmf][PO_C40_OPENEYE2*2+1];const auto* idle=cmd_m_img[cmf]+cmd_m_cnt[cmf][PO_C40_OPENEYE2*2]*4;
 for(int i=0;i<count;++i)neutral.push_back(idle[i*4]);
 const auto* parts=cmd_m_img[cmf]+cmd_m_cnt[cmf][body.motion*2]*4;float best=0;
 for(int i=0;i<cmd_m_cnt[cmf][body.motion*2+1];++i){
  const auto* p=parts+i*4;const int image=p[0],type=p[3];const auto* box=cmd_i_offset[cmf]+image*4;
  if((type&6)!=0||std::find(neutral.begin(),neutral.end(),image)!=neutral.end()||box[2]<=0||box[3]<box[2]*2)continue;
  const float score=box[3]/(float)box[2];if(score<=best)continue;best=score;
  out.active=true;out.zoom=((type>>6)+1)*z;out.left=body.x+p[1]*z;out.top=body.y-p[2]*z;out.width=box[2]*out.zoom;
  out.sx=box[0];out.sy=box[1];out.w=box[2];out.h=box[3];out.flip=(LEFT+type)%2;out.blend=(type&8)?1:0;
  out.alpha=(type&0x30)?32*(4-((type&0x30)>>4))/4:32;out.image=COMMON_CMF_IMG;
  for(int page=0;page<3&&image>=cmf_i_div[cmf][page*2];++page)out.image=cmf_i_div[cmf][page*2+1];
 }
 return out;
}
bool beamContact(const Beam& beam,const Target& target){
 return beam.active&&beam.left<target.x+target.w&&beam.left+beam.width>target.x&&target.y-target.h<beam.top;
}
void drawBeam(const Beam& beam){
 if(!beam.active||beam.h<=0)return;
 if(!sprite[beam.image])LoadImg(beam.image);
 const float step=beam.h*beam.zoom,bottom=(float)AdaptiveUi::sceneBottom(0);
 for(float y=beam.top-step;y>bottom-step;y-=step)
  DrawImage(beam.w,beam.h,beam.sx,beam.sy,(int)beam.left,(int)y,beam.flip,0,0,beam.blend,beam.alpha,beam.zoom,sprite[beam.image],beam.image);
 if(getenv("CS_QA_FOGRA_CONTACT_REVIEW"))MemRectFrameThick((int)beam.left,(int)beam.top,(int)beam.width,(int)(beam.top-bottom),0x60FF90,1);
}
