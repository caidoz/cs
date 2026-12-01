// Native review only: actual renderer, actual sprites and input registry.
void uiActionButtonReview(){
 static int stage=0,hold=0;
 if(stage>=3||reviewCapturePending)return;
 ResetRectPoint();MemRect(0,DY,DX,DY,0x101820);
 const float s=DX/640.f;
 const int colors[4]={RaisedButton::Red,RaisedButton::Green,RaisedButton::Blue,RaisedButton::Yellow};
 bool valid=true;
 for(int row=0;row<8;++row)for(int type=0;type<3;++type){
  const int x=(int)((16+type*208)*s),top=DY-(int)((62+row*94)*s),w=(int)(192*s),h=(int)((stage==2?(row<4?28:40):54)*s);
  UiAction::Button b;b.content=(UiAction::Content)type;b.fill=colors[row/2];b.enabled=row%2==0;b.command=TOUCH_FUNC_SHOP;
  b.title=type==0?"TEXT":type==1?"ICON + AMOUNT":"ACTION / COST";
  b.text=type==0?u8"확인":type==1?"1,100":"10";b.primary.image=type==2?ICON_EVENT_2SWORD:ICON_GOLD;b.secondary.image=ICON_HEART;
  b.pressed=stage==1;
  const int previousGray=grayScale,previousColor=baseColor,previousFont=fontColor,previousAlpha=m_lgrpAlpha;
  DrawUiActionButton(x,top,w,h,b);
  valid=valid&&grayScale==previousGray&&baseColor==previousColor&&fontColor==previousFont&&m_lgrpAlpha==previousAlpha;
  valid=valid&&(GetTouchFunc(x+w/2,top-h/2)==(b.enabled?TOUCH_FUNC_SHOP:0));
 }
 if(++hold<3)return;hold=0;
 reviewTrace(valid?"PASS shared buttons preserve render state and disable input":"FAIL shared button state/input");
 reviewCapture(stage==0?"buttons-enabled-disabled":stage==1?"buttons-pressed":"buttons-compact");
 if(++stage==3)reviewTrace("DONE shared button review");
}
