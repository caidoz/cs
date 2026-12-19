// Render the same CMF projectile-only poses used by BulletBoomerangDraw.
// Detached fixture owns its equipment; no projectile/owner/world slot mutation.
if(review&&std::getenv("CS_BOOMERANG_FLIGHT_REVIEW")){
    static int page=0,hold=0;if(page>=35||reviewCapturePending)return;
    SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
    OBJECT actor=hero;actor.type=actor.cmf=MAXX;actor.drawHandler=PLAYERDRAW;
    for(int e=0;e<TOTALEQUIP;++e){actor.equip[e]={};actor.equip[e].type=EMPTY;actor.equipImg[e]=0;}
    actor.equip[EQUIP_WEAPON].type=ITEM_BOOMERANG;actor.equip[EQUIP_WEAPON].detail=page;actor.equip[EQUIP_WEAPON].lv=1;actor.equipImg[EQUIP_WEAPON]=page+1;
    if(cmfLoaded[MAXX]!=MAXX)CmfRead(MAXX,MAXX);
    char title[90];snprintf(title,sizeof(title),"BOOMERANG %02d / ACTUAL AIRBORNE CMF / BOTH DIRECTIONS",page+1);label(title,DX/2,DY-22,.4f,0xFFE071);
    for(int row=0;row<4;++row){
        const int dir=row<2?RIGHT:LEFT,base=row%2?PO_C2_GROUND_BUME0:PO_C2_A_BUME0;
        actor.dirX=actor.dirF=dir;
        for(int col=0;col<4;++col)DrawPlayer(&actor,base+col,80+col*160,DY-160-row*190,dir,1.25f,0,false,true);
    }
    if(++hold>4){char file[48];snprintf(file,sizeof(file),"ranged-flight-%02d",page+1);reviewCapture(file);reviewTrace("PASS real airborne boomerang CMF frames both directions");hold=0;if(++page==35)reviewTrace("DONE ranged flight native review");}
    return;
}
