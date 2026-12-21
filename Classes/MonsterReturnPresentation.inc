// Tree return view, composed from the unchanged native bark and foliage parts.
// Only used by normal combat's outbound walk; atlas/CMF data stays immutable.
namespace NativeRig {
static int treeBackReviewDraws=0;
static std::vector<int> treeBackReviewParts;
bool drawTreeReturnBack(int npc,int cmf,int motion,int x,int y,int dir,float zoom){
 if(species(npc)!=ENEMY_TREE||dir!=RIGHT||motion<0||motion>=cmf_m_cnt[cmf])return false;
 const int count=cmd_m_cnt[cmf][motion*2+1];
 const short* parts=cmd_m_img[cmf]+cmd_m_cnt[cmf][motion*2]*4;
 const short* trunk=nullptr;bool mouth=false;
 for(int i=0;i<count;++i){const auto* p=parts+i*4;if(p[0]==IMG_C4_10)trunk=p;if(p[0]==IMG_C4_11)mouth=true;}
 if(!trunk||!mouth)return false;
 const bool audit=review&&std::getenv("CS_MONSTER_RETURN_REVIEW");
 if(audit){++treeBackReviewDraws;treeBackReviewParts.clear();}
 for(int i=0;i<count;++i){const auto* p=parts+i*4;
  int part=p[0],px=p[1],py=p[2],type=p[3];
  // Eye overlays and the open mouth belong to the front. Continue the original
  // plain bark upward under the canopy, without scaling or painting new pixels.
  if(part==IMG_C4_12||part==IMG_C4_13)continue;
  if(part==IMG_C4_11){part=IMG_C4_10;px=trunk[1];type=trunk[3];}
  if(audit)treeBackReviewParts.push_back(part);
  const auto* box=cmd_i_offset[cmf]+part*4;
  int img=COMMON_CMF_IMG;
  for(int j=0;j<3&&part>=cmf_i_div[cmf][j*2];++j)img=cmf_i_div[cmf][j*2+1];
  if(!sprite[img])LoadImg(img);
  const float z=((type>>6)+1)*zoom;
  DrawImage(box[2],box[3],box[0],box[1],x-(px*zoom+box[2]*z),y-py*zoom,(dir+type)%2,0,0,0,m_lgrpAlpha,z,sprite[img],img);
 }
 return true;
}
}
