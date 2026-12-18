// Artwork-only camera. Coordinates and touch targets outside its scoped world
// draw stay unchanged. Preserve each pooled sprite's authored transform.
namespace ConversationSceneTransform {float zoom=1,dx=0,dy=0;}
void SetConversationSceneTransform(float zoom,float dx,float dy){
 ConversationSceneTransform::zoom=zoom;ConversationSceneTransform::dx=dx;ConversationSceneTransform::dy=dy;
}
void TransformConversationScenePoint(float& x,float& y){
 using namespace ConversationSceneTransform;
 x=x*zoom+dx;y=y*zoom+dy;
}
// World sprites are cropped before their camera transform. Convert a screen
// viewport back to source coordinates so a pan can reveal previously offscreen art.
void SetConversationSceneViewportClip(int x,int top,int width,int height){
 using namespace ConversationSceneTransform;
 if(zoom==1&&dx==0&&dy==0){SetSectionClip(x,top,width,height,false);return;}
 const float z=std::max(.001f,zoom);
 const int left=(int)std::floor((x-dx)/z),right=(int)std::ceil((x+width-dx)/z);
 const int upper=(int)std::ceil((top-dy)/z),bottom=(int)std::floor((top-height-dy)/z);
 // Do not clamp the source rectangle against the untransformed viewport again.
 SetSectionClip(left,upper,right-left,upper-bottom,true);
}
void VisitConversationSceneSprite(cocos2d::Sprite* sprite){
 using namespace ConversationSceneTransform;
 const auto position=sprite->getPosition();const float sx=sprite->getScaleX(),sy=sprite->getScaleY();
 if(zoom!=1||dx!=0||dy!=0){sprite->setPosition(position*zoom+cocos2d::Vec2(dx,dy));sprite->setScaleX(sx*zoom);sprite->setScaleY(sy*zoom);}
 AdaptiveUi::visit(sprite);sprite->setPosition(position);sprite->setScaleX(sx);sprite->setScaleY(sy);
}
