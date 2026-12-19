// Native review only: actual renderer, actual sprites and input registry.
void uiActionButtonReview(){
 if(getenv("CS_BATTLE_BUTTON_REVIEW")){
  static int sample=0;if(sample>=2||reviewCapturePending)return;
  ResetRectPoint();MemRect(0,DY,DX,DY,0x101820);const auto l=layout();bool valid=true;
  const Box boxes[3]={l.cannon,l.attack,l.spin};const int kinds[3]={ChoiceCannon,ChoiceAttack,ChoiceSpin};
  for(int i=0;i<3;++i){
   choice(boxes[i],kinds[i],sample==0);
   const auto& face=UiAction::inputBounds().back().face;const auto& b=boxes[i];
   valid=valid&&face.x==b.x&&face.top==b.y&&face.w==b.w&&face.h==b.h;
   int x=b.x,top=b.y,w=b.w,h=b.h;const bool enabled=UiAction::remapInput(x,top,w,h);
   valid=valid&&enabled==(sample==0)&&x==b.x&&top==b.y&&w==b.w&&h==b.h;
  }
  reviewTrace(valid?"PASS battle action faces and input keep all three authored rectangles":"FAIL battle action geometry");
  reviewCapture(sample==0?"battle-buttons-enabled":"battle-buttons-disabled");
  if(++sample==2)reviewTrace("DONE battle button size review");return;
 }

 static int stage=0,hold=0;
 if(stage>=5||reviewCapturePending)return;
 ResetRectPoint();MemRect(0,DY,DX,DY,0x101820);
 const float s=DX/640.f;
 const int colors[4]={RaisedButton::Red,RaisedButton::Green,RaisedButton::Blue,RaisedButton::Yellow};
 bool valid=true;
 if(stage>=3){
  FILE* csv=nullptr;if(stage==4&&hold==0)csv=fopen((std::string(std::getenv("CS_MERGE_REVIEW_PATH"))+"centers.csv").c_str(),"w");
  if(csv)fprintf(csv,"x,top,w,h,down\n");
  const long long values[8]={0,200,40000,50000,GOLD_MAX,1000000,999,9223372036854775807LL};
  const char* words[4]={u8"확인","Ag","123,456",u8"진행 중"};
  const int heights[4]={32,40,48,64};
  for(int row=0;row<8;++row){
   UiAction::Button b;b.fill=RaisedButton::Blue;b.command=TOUCH_FUNC_SHOP;
   int w=200,h=heights[row%4],x=32,top=DY-(int)((62+row*94)*s);
   if(stage==3){
    b.content=UiAction::IconText;b.amount=values[row];b.resource=row==1?UiAction::EnergyResource:UiAction::GoldResource;
    b.primary.image=row==1?ICON_HEART:ICON_GOLD;b.sizeRole=UiAction::PriceSize;
    const int chars=std::max(row==1?3:6,(int)UiAction::Sizing::amount(values[row]).size());
    w=UiAction::Sizing::resourceWidth(chars);h=UiAction::Sizing::PriceHeight;
    b.title="AMOUNT";
   }else {b.text=words[row%4];b.widthRole=UiAction::MediumWidth;b.pressed=row>=4;}
   x=(int)(x*s);w=(int)(w*s);h=(int)(h*s);
   DrawUiActionButton(x,top,w,h,b);
   const auto& face=touchRect[touchIndex-1];x=face[0];top=face[1];w=face[2];h=face[3];
   const int logicalW=(int)std::round(w/s);
   valid=valid&&h==(int)(48*s)&&(logicalW==96||logicalW==176||logicalW==304||(stage==3&&row==7&&logicalW>320));
   valid=valid&&GetTouchFunc(x+w/2,top-h/2)==TOUCH_FUNC_SHOP;
   valid=valid&&GetTouchFunc(x+1,top-1)==TOUCH_FUNC_SHOP&&GetTouchFunc(x+w-1,top-h+1)==TOUCH_FUNC_SHOP;
   valid=valid&&GetTouchFunc(x-1,top-2)==0&&GetTouchFunc(x+w+1,top-2)==0;
   if(csv)fprintf(csv,"%d,%d,%d,%d,%d\n",x,top,w,h,b.pressed?RaisedButton::press(h,RetroUi::Pixel(DX)):0);
  }
  if(csv)fclose(csv);
  if(++hold<3)return;hold=0;
  reviewTrace(valid?"PASS sizing rules and exact price input bounds":"FAIL sizing rules/input");
  reviewCapture(stage==3?"buttons-currency-limits":"buttons-text-centers");
  if(++stage==5)reviewTrace("DONE shared button review");return;
 }
 FILE* geometry=hold==0?fopen((std::string(std::getenv("CS_MERGE_REVIEW_PATH"))+"bounds-"+std::to_string(stage)+".csv").c_str(),"w"):nullptr;
 if(geometry)fprintf(geometry,"enabled,x,top,w,h\n");
 for(int row=0;row<8;++row)for(int type=0;type<3;++type){
  const int x=(int)((16+type*208)*s),top=DY-(int)((62+row*94)*s),w=(int)(192*s),h=(int)((stage==2?(row<4?28:40):54)*s);
  UiAction::Button b;b.content=(UiAction::Content)type;b.fill=colors[row/2];b.enabled=row%2==0;b.command=TOUCH_FUNC_SHOP;
  b.title=type==0?"TEXT":type==1?"ICON + AMOUNT":"ACTION / COST";
  b.text=type==0?u8"확인":type==1?"1,100":"10";b.primary.image=type==2?ICON_EVENT_2SWORD:ICON_GOLD;b.secondary.image=ICON_HEART;
  b.pressed=stage==1;if(stage==2)b.sizeRole=UiAction::CompactSize;
  const int previousGray=grayScale,previousColor=baseColor,previousFont=fontColor,previousAlpha=m_lgrpAlpha;
  DrawUiActionButton(x,top,w,h,b);
  const auto& mapping=UiAction::inputBounds().back();const auto& face=mapping.face;
  valid=valid&&(face.w==(int)(96*s)||face.w==(int)(176*s)||face.w==(int)(304*s));
  valid=valid&&face.h==(int)((stage==2?32:48)*s);
  if(geometry)fprintf(geometry,"%d,%d,%d,%d,%d\n",b.enabled?1:0,face.x,face.top,face.w,face.h);
  valid=valid&&grayScale==previousGray&&baseColor==previousColor&&fontColor==previousFont&&m_lgrpAlpha==previousAlpha;
  valid=valid&&(GetTouchFunc(x+w/2,top-h/2)==(b.enabled?TOUCH_FUNC_SHOP:0));
 }
 if(geometry)fclose(geometry);
 if(++hold<3)return;hold=0;
 reviewTrace(valid?"PASS shared buttons preserve render state and disable input":"FAIL shared button state/input");
 reviewCapture(stage==0?"buttons-enabled-disabled":stage==1?"buttons-pressed":"buttons-compact");
 ++stage;
}
