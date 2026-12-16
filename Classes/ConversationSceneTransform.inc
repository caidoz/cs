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
void VisitConversationSceneSprite(cocos2d::Sprite* sprite){
 using namespace ConversationSceneTransform;
 const auto position=sprite->getPosition();const float sx=sprite->getScaleX(),sy=sprite->getScaleY();
 if(zoom!=1||dx!=0||dy!=0){sprite->setPosition(position*zoom+cocos2d::Vec2(dx,dy));sprite->setScaleX(sx*zoom);sprite->setScaleY(sy*zoom);}
 AdaptiveUi::visit(sprite);sprite->setPosition(position);sprite->setScaleX(sx);sprite->setScaleY(sy);
}
