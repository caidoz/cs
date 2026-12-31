// Returning trees use the complete native pose with one shared direction.
// A horizontal turn is the authored view; never fabricate a rear trunk from parts.
namespace NativeRig {
static int treeBackReviewDraws=0;
static std::vector<int> treeBackReviewParts;
bool drawTreeReturnBack(int npc,int cmf,int motion,int x,int y,int dir,float zoom){
 if(species(npc)!=ENEMY_TREE||dir!=RIGHT||motion<0||motion>=cmf_m_cnt[cmf])return false;
 if(review&&std::getenv("CS_MONSTER_RETURN_REVIEW")){
  ++treeBackReviewDraws;treeBackReviewParts.clear();
  const int count=cmd_m_cnt[cmf][motion*2+1];
  const short* parts=cmd_m_img[cmf]+cmd_m_cnt[cmf][motion*2]*4;
  for(int i=0;i<count;++i)treeBackReviewParts.push_back(parts[i*4]);
 }
 DrawCmfDetail(cmf,motion,x,y,dir,zoom,false,false);
 return true;
}
}
