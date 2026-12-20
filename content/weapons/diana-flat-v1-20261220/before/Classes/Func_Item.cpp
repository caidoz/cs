#include "ProgressionEconomy.h"
#include "SeasonPass.h"
#include "HeroRegionFragmentLedger.h"
#include "HeroFragmentPacing.h"
#include "HeroFragmentGrowth.h"
#include "SavedDefenseContext.h"
const SavedDefenseContext* gSavedDefenseContext=nullptr;
#include "HeroLevelModel.h"
#include "Core.h"
#include "Func_MergeRoulette.h"
#include "Data.h"
#include "Func.h"
#include "Text.h"
#include "Data/CastleFacilities.h"
#include "CastleRoomGrowth.h"
#include "MaterialEconomy.h"
#include "Data/MergeTreeData.h"
#include "NativeGearIcons.h"
#include "NativeSkillObjects.h"
#include "BoundedUtf8.h"
#include <deque>
#include <memory>
#include <fstream>
namespace { std::deque<ITEM> inventoryOverflow; }
ITEM& InventoryOverflowAt(int index){
 while(index>=(int)inventoryOverflow.size()){
  ITEM item={};item.type=EMPTY;
  for(int n=0;n<12;++n)item.option[n][0]=EMPTYINT;
  for(int n=0;n<MAXSOCKET;++n)item.socket[n]=EMPTYINT;
  inventoryOverflow.push_back(item);
 }
 return inventoryOverflow[index];
}
int InventorySlots(){return TOTALINVENTORY+(int)inventoryOverflow.size();}
void InventoryClearOverflow(){inventoryOverflow.clear();}
std::vector<ITEM> InventoryOverflowSnapshot(){return {inventoryOverflow.begin(),inventoryOverflow.end()};}
void InventoryRestoreOverflow(const std::vector<ITEM>& items){inventoryOverflow.assign(items.begin(),items.end());}
int InventoryUsed(){int count=0;for(int i=0;i<InventorySlots();++i)if(robin.inven[i].type!=EMPTY)++count;return count;}

long long GetStageAdmissionFee(void)
{
	long long betGold;// = GetCharPrice(ROBIN);

	//robin.stage = 10;
	//robin.room = 4;

	//TEST
	betGold = (robin.stage * TOTALROOM + robin.room + 1) * stageGold[robin.stage * TOTALROOM + robin.room];

	return betGold;

	betGold = GetCharPrice(ROBIN);

	if (robin.heroesSetting[DIANA])
		betGold += GetCharPrice(DIANA);
	if (robin.heroesSetting[MAXX])
		betGold += GetCharPrice(MAXX);
	
	return betGold;
}

long long GetStageAdmissionHeart(int stage)
{
	// Energy admission was removed. Roulette hearts remain a separate run resource.
	return 0;
}

ITEM* GetItemPtr(int idx)
{
	//포인터 -> 인덱스 규칙
	//0 ~ 120 : robin.inven
	//300 ~ 400 : a.shop
	//400 ~ 600 : robin.charData[pObj->type].equip
	//600 : tempItem
	//700 ~ 1000 : rankerDetail.costume
	//1000 ~ 1500 : rewardItem

	if (idx < ITEMPTR_SHOP)
		return &robin.inven[idx - ITEMPTR_INVEN];
	else if (idx < ITEMPTR_EQUIP)
		return &a.shop[idx - ITEMPTR_SHOP];
	else if (idx < ITEMPTR_TEMPITEM) {
		return &ao[(idx - ITEMPTR_EQUIP) / TOTALEQUIP].equip[(idx - ITEMPTR_EQUIP) % TOTALEQUIP];
	}
	else if (idx == ITEMPTR_TEMPITEM)
		return &tempItem;
	//else if (idx >= ITEMPTR_RANKERITEM && idx < ITEMPTR_RANKERITEM + 100)
	//	return &rankerDetail.costume[idx - ITEMPTR_RANKERITEM];
	else if (idx >= ITEMPTR_ARENAITEM && idx < ITEMPTR_ARENAITEM + MAXARENAITEM)
		return &rewardItem[idx - ITEMPTR_ARENAITEM];
	else if (idx >= ITEMPTR_HELPITEM && idx < ITEMPTR_HELPITEM + MAXHELPITEM)
		return &helpItem[idx - ITEMPTR_HELPITEM];
	else
		return 0;
}

//������Ʈ ���·� �������� ������Ų��
int DropItem(OBJECT* pObj, int type)
{
	int i, rand;

	PlayMusic(M_JUMP);//PlayMusic(M_JUMP);
	//��õ���� �������?�÷��̾ ���?��
	//1. ��õ������ �ش��ϴ� ����ġ
	//2. 2.5%(�뷫 100��)�� �����?18���� �������? 1.8���� ������, 0.18���� �������?
	//3. �� 225000�� ���?������ 150�� ���?
	//4. 1.4%(�뷫 70��)�� �������� 7���� ���޷�����, 7���� ��ͷ�����?
	//5. 650개의 소모성아이템
	//6. 140���� ������ 25���� ���޺���, 2.5���� ��ͺ���? 0.25���� ��������
	//7. 1150개의 재료들
	for (i = ITEMOBJ; i < TOTALOBJECT; i++) {
		OBJECT* pNew = &ao[i];

		if (pNew->active == false) {
			memset(pNew, 0, sizeof(OBJECT));
			pNew->active = true;
			pNew->zoom = DROPITEMZOOM;
			pNew->x = pNew->nx = pObj->x;
			pNew->y = pObj->y;// -(float)5 * _2X * pNew->zoom;
			pNew->ny = pObj->y;
			pNew->cx = (float)16 * _2X * pNew->zoom;
			pNew->cy = (float)16 * _2X * pNew->zoom;
			pNew->cpx = (float)-8 * _2X * pNew->zoom;
			pNew->cpy = (float)-16 * _2X * pNew->zoom;
			pNew->type = OBJ_ITEM;
			pNew->dirY = UP;
			pNew->status = JUMP;
			pNew->str = 1;
			pNew->moveHandler = ITEMMOVE;
			pNew->drawHandler = NEUTRALDRAW;
			pNew->def = type;	//type
			pNew->ax = 1;
			pNew->mom = 1;

			if (type == ITEM_BOX) {
				pNew->etc = SelectCastleRewardBox(
					robin.castle);
				pNew->drawHandler = BOXDRAW;
				pNew->zoom = 0.2f + 0.02f * (pNew->etc - BOX_REWARD0);

			}
			else {
				//����Ʈ�� || ������ || �Ź� �� �������� �ٷ� �Ʒ��� ����߸���?(�����ɸ�)
				if (robinmap == GACHAROOM) {
					//pNew->y = pObj->y;
					//pNew->jumpFrame = 0;
					pNew->y -= (float)64 * _2X * pNew->zoom;
					pNew->jumpFrame = 3;
					pNew->dx = (float)(-12 * _2X + Random(24) * _2X) * pNew->zoom;
				}
				else if (drawHandle == MD_DEMO) {
					if (type == ITEM_GOLD) {
						pNew->y -= (float)(64 * _2X) * pNew->zoom;
						pNew->jumpFrame = 3;
						pNew->dx = (float)(-12 * _2X + Random(24) * _2X) * pNew->zoom;
					}
				}
				else {
					pNew->y -= (float)(32 * _2X) * pNew->zoom;
					pNew->jumpFrame = 3;
					pNew->dx = (float)(-2 * _2X + Random(4 * _2X)) * pNew->zoom;
				}

				if (type >= 2000) {		//가챠
					rand = Random(10000);

					pNew->def = type - 2000;


					// ����ϰ�� ���� ���߱�
					int k, randSum = 0;

					for (k = 0; k < 8; k++) {
						if (rand < gachaRate[k]) {
							pNew->lv = (k + 1) * 10 + Random(10);
							break;
						}
					}

					if (drawHandle == MD_DEMO) {
						pNew->apx = itemArray[pObj->etc * 3 + 1];
						pNew->apy = itemArray[pObj->etc * 3 + 2];
					}
					else {
						//detail 결정
						if (pNew->def == ITEM_NECK || pNew->def == ITEM_RING)
							pNew->apx = MakeItemDetail(pNew->def, pNew->lv);
						else {
							for (k = 0; k < 8; k++) {
								if (rand < gachaRate[k]) {
									pNew->apx = k;
									//if (pNew->apx == GRADE_SET)
									//	pNew->apx--;
									break;
								}
							}
						}
						//type과 lv, detail로 grade 결정
						pNew->apy = MakeItemGrade(pNew->def, pNew->lv, pNew->apx);
					}
					//위의 결정사항을 통해 아이콘을 결정
					pNew->ay = GetItemIcon(pNew->def, pNew->apx, pNew->apy);
					//아이템 이름
					pNew->name = TEXT_ITEMNAME_START + GetItemName(pNew->def, pNew->apx, pNew->apy);

					//�� 4�� �̻��̸� ȭ���� ��������
				}
				else if (type >= 1000) {
					pNew->def = type - 1000;

					if (pNew->def == ITEM_GOLD) {
						pNew->apy = GRADE_NORMAL;
						//
						pNew->apx = RoundDiv(((4 + pObj->lv) * 2 + Random(pObj->lv + 1)) * (100 + pObj->ps[PS_GOLDMOD]), 40);
						pNew->name = -1;
						pNew->ay = ICON_GOLD;
					}
					else {
						if (pNew->def <= ITEM_GEM) {
							//���?���� ���?
							rand = Random(10000);
							//rand = 9999;
							caveItemGrade = false;

							if (rand <= caveItemPer[caveMap - 1][caveMapData * 4])
								pNew->apy = GRADE_NORMAL;
							else if (rand <= caveItemPer[caveMap - 1][caveMapData * 4 + 1])
								pNew->apy = GRADE_SUPERIOR;
							else if (rand <= caveItemPer[caveMap - 1][caveMapData * 4 + 2])
								pNew->apy = GRADE_RARE;
							else if (rand <= caveItemPer[caveMap - 1][caveMapData * 4 + 3]) {

								pNew->apy = GRADE_SET;

								caveItemGrade = true;
								caveItemText = caveItemType * 4;
							}
						}
						caveItemDetail = caveMap - 1;

						//detail 결정
						//장비
						if (pNew->def < ITEM_NECK) {

							pNew->lv = MakeItemLevel(pNew->def, pObj->lv) + (caveItemGrade == true && pNew->apy == GRADE_SET ? Random(20) : 0);
							pNew->apx = (caveItemGrade == true && pNew->apy == GRADE_SET ? caveMap - 1 + 4 : MakeItemDetail(pNew->def, pObj->lv));

						}
						else if (pNew->def == ITEM_RING || pNew->def == ITEM_NECK) {

							pNew->lv = MakeItemLevel(pNew->def, 30 + (pNew->apy == GRADE_SET ? 50 + Random(20) : Random(30)));
							if (pNew->apy != GRADE_SET)
								pNew->apx = MakeItemDetail(pNew->def, pObj->lv);
							else if (pNew->apy == GRADE_SET)
								pNew->apx = (Random(3) * 4) + caveItemDetail + (caveItemType == ITEM_RING ? 12 : 0);

						}
						else if (pNew->def == ITEM_GEM) {
							rand = Random(1000);
							if (rand < 200)
								pNew->apy = GRADE_NORMAL;
							else if (rand < 600)
								pNew->apy = GRADE_SUPERIOR;
							else if (rand < 900)
								pNew->apy = GRADE_RARE;
							else if (rand <= 1000)
								pNew->apy = GRADE_EPIC;

							caveItemGrade = false;

							pNew->apx = ITEM_GEM_RUBY + Random(6);
						}


						if ((pNew->def == ITEM_NECK || pNew->def == ITEM_RING) && pNew->apy == GRADE_SET) {
							pNew->ay = caveItemAcc[pNew->apx] + (caveItemType == ITEM_RING ? 28 : 0);
							pNew->name = TEXT_RA1_NECK + pNew->apx;
						}
						else {

							//위의 결정사항을 통해 아이콘을 결정
							pNew->ay = GetItemIcon(pNew->def, pNew->apx, pNew->apy);
							//아이템 이름
							pNew->name = TEXT_ITEMNAME_START + (caveItemGrade == true ? (pNew->def * 4) + TEXT_RA1_SWORD - TEXT_ITEMNAME_START + caveItemDetail : GetItemName(pNew->def, pNew->apx, pNew->apy));

						}

					}
				}
				// 투기장에서의 드랍템
				else if (type >= 300) {
					rand = Random(10000);

					pNew->def = type - 300;

					if (pNew->def == ITEM_GOLD) {
						pNew->apy = GRADE_NORMAL;
						pNew->apx = RoundDiv(((4 + pObj->lv) * 2 + Random(pObj->lv + 1)) * (100 + pObj->ps[PS_GOLDMOD]), 40);
						pNew->name = -1;
						pNew->ay = ICON_GOLD;
					}
					// �����ϰ��?���������
					else if (pNew->def == ITEM_GEM) {
						//보석의 등급
						//고급 : 80%
						//���?: 18% : 30���� �̻� ���� ���?
						//���� : 2% : 60���� �̻� ���� ���?
						pNew->apy = MakeItemGrade(pNew->def, pObj->lv, MakeItemDetail(pNew->def, pObj->lv));

						if (pNew->apy == GRADE_SET || pNew->apy == GRADE_LEGEND)
							pNew->apy--;
						pNew->apx = ITEM_GEM_RUBY + Random(6);
					}
					else if (pNew->def == ITEM_RING || pNew->def == ITEM_NECK) {
						pNew->lv = MakeItemLevel(pNew->def, pObj->lv);

						//detail 결정
						pNew->apx = MakeItemDetail(pNew->def, pObj->lv);
						//type과 lv, detail로 grade 결정
						pNew->apy = MakeItemGrade(pNew->def, pObj->lv, pNew->apx);
					}
					// ����ϰ�� ���� ���߱�
					else {
						int k, randSum = 0;
						pNew->lv = pObj->lv;

						if (pNew->apy == GRADE_LEGEND)
							pNew->apx = 6 + Random(2);
						else if (pNew->apy == GRADE_EPIC)
							pNew->apx = 3 + Random(4);
						else
							pNew->apx = MakeItemDetail(pNew->def, pNew->lv);
					}

					pNew->apx = MakeItemDetail(pNew->def, pNew->lv);
					pNew->apy = MakeItemGrade(pNew->def, pNew->lv, pNew->apx);
				}

				pNew->ay = GetItemIcon(pNew->def, pNew->apx, pNew->apy);
				pNew->name = TEXT_ITEMNAME_START + GetItemName(pNew->def, pNew->apx, pNew->apy);
			}
			//전투 드랍 상자와 금화는 생성 높이는 몬스터 위치 그대로 유지하되,
			//낙하 종료선은 지형의 중간 단이 아니라 주인공이 서 있는 Y로 통일한다.
			if ((drawHandle == MD_PLAY || drawHandle == MD_BATTLE
				|| drawHandle == MD_BOSSRAID) &&
				ao[PLAYER].active == true &&
				(pNew->def == ITEM_BOX || pNew->def == ITEM_GOLD
					|| pNew->def == ITEM_HEART))
				pNew->ny = ao[PLAYER].y;

			return i;
		}
	}

	switch (type) {
	case ITEM_GOLD:
		PlayMusic(M_COIN);
		break;
	}

	return -1;
}

void MakeBoxDropPercent(void)
{
	int i, j;

	for (i = 0; i < TOTAL_BOX; i++) {
		int sourceRow = Min(i, boxDropProc_ROWS - 1);
		for (j = 0; j < TOTAL_BOXDROP; j++) {
			boxDropPercent[i][j] = (j == 0 ? (float)boxDropProc[sourceRow][j] / 100 : (float)(boxDropProc[sourceRow][j] - boxDropProc[sourceRow][j - 1]) / 100);
		}
	}
}

void MakeItem(ITEM* it, int type, int lv, int grade, int detail, int set)
{
	int i, j, prefix, suffix, t = 0, optionGrade[6];
	char gr[3];
	char pr[100];
	char su[100];
	char name[100];

	int name_idx1 = -1, name_idx2 = -1;

	//초기화
	memset(it, 0, sizeof(ITEM));

	for (i = 0; i < 12; i++)
		it->option[i][0] = EMPTYINT;

	for (i = 0; i < 6; i++)
		it->socket[i] = EMPTYINT;

	switch (type) {
		//default:
		//    break;
	case ITEM_NECK:
	case ITEM_RING:
		if (grade == GRADE_LEGEND)
			grade = GRADE_EPIC;

		if (grade == GRADE_SET)
			grade = GRADE_RARE;

		break;
	case ITEM_GEM:
		if (grade == GRADE_LEGEND)
			grade = GRADE_EPIC;

		else if (grade == GRADE_SET)
			grade = GRADE_RARE;

		else if (grade == GRADE_NORMAL)
			grade = GRADE_SUPERIOR;
		break;
	}

	//등급은 무조건 0으로 고정한다.
	//위 switch가 타입별로 등급을 올려주는 경우(ITEM_GEM의 GRADE_NORMAL -> GRADE_SUPERIOR)가
	//있어서 함수 첫머리가 아니라 그 뒤에서 덮어써야 결과가 확실히 0이 된다.
	//아래 값/옵션 계산도 이 지역변수를 보므로 여기서 한 번만 바꿔주면 전부 따라간다.
	grade = 0;

	it->type = type;
	it->lv = lv;
	it->detail = detail;
	it->grade = grade;

#ifdef SOCKET
	it->count = 1;
#else
	it->count = 0;
#endif
	it->cooldown = Proc(proc10, Min(10, lv / 10 + 1));
	it->exp = 0;

	//it->materialExp = itemExp[itemLevelLimit[2 * it->detail + 1]];//장비 별개수의 초기 업그레이드에 드는 값으로 수정해 준다.

	//�����?���?
	switch (type) {
	default:
		if (caveMap) {
			switch (it->type) {
			case ITEM_NECK:
			case ITEM_RING:

				it->value = MakeItemValue(type, (it->grade == GRADE_SET ? caveItemAcc[it->detail] : it->detail), grade, lv);

				break;
			default:
				it->value = MakeItemValue(type, 7, grade, lv);

				if (grade == GRADE_SET) {
					if (it->type < ITEM_HELM) //무기
						it->value += UpDiv(it->value, 4) + Random(30);
					//else //장비
					//	it->value += UpDiv(it->value, 10) + Random(30);
				}

				break;
			}
		}
		else
			it->value = MakeItemValue(type, detail, grade, lv);

		if (grade == GRADE_LEGEND) {

			int what = type * 2 + detail - 6;

			it->count = Proc(proc6, Min(6, lv / 10 + 1));
			it->value += UpDiv(it->value, 7);

			for (i = 0; i < 6; i++) {
				it->option[i][0] = legendItem[what * LEGENDITEMDATASIZE + i * 3];
				it->option[i][1] = legendItem[what * LEGENDITEMDATASIZE + i * 3 + 1] + Random(legendItem[what * LEGENDITEMDATASIZE + i * 3 + 2] + 1);
			}
		}
		else {
			//�ӽ�����ҿ�?���������?�������� ��ȭ/�ɼǻ������� ���� �ʴ´�.
#ifdef DEBUG
			if (idx == ITEMPTR_TEMPITEM && drawHandle != MD_SIMUL) {
				j = 0;
				break;
			}
#else
			if (it == &tempItem) {
				j = 0;
				break;
			}
#endif

			//기본값 결정

			it->value += Random(UpDiv(it->value * 20, 100) + 1);
			it->subValue += Random(UpDiv(it->value * 20, 100) + 1);

			if (type == ITEM_RING && it->detail < 5)
				it->value = Min(100, it->value);

			//소켓 생성
			switch (grade) {
			case GRADE_RARE:
			case GRADE_SET:
				//최대 4개의 소켓까지 생성
				it->count = Proc(proc4, Min(4, lv / 15 + 1));
				break;
			case GRADE_EPIC:
				//최대 5개의 소켓까지 생성
				it->count = Proc(proc5, Min(5, lv / 12 + 1));
				break;
			case GRADE_LEGEND:
			case GRADE_NORMAL:
			case GRADE_SUPERIOR:
				//최대 6개의 소켓까지 생성
				it->count = Proc(proc6, Min(6, lv / 10 + 1));
				break;
			}

			//강화레벨
			if (grade < GRADE_RARE && caveItemGrade == false)
				it->cooldown = Proc(proc10, Min(10, lv / 10 + 1));

			//�ɼ� ���� ����
			switch (grade) {
			default:
				//case GRADE_NORMAL:
					//�Ϲ� �������� ���� ������ �ɼǻ����� ���� �ʴ´�.
				j = 0;
				break;
			case GRADE_SUPERIOR:

				//1~2���� �ɼ��� ������ Ȯ���� ����
				j = Random(2) + 1;
				break;
			case GRADE_RARE:
				//3~5���� �ɼ��� ������ Ȯ���� ����
				j = Random(4) + 2;
				break;
			case GRADE_SET:
				//세트번호 입력
				if (set == 0) {
					j = Random(2);
					if (caveMap == 0)
						it->set = j * 100 + setItem[((itemStartCnt[type] + detail) * 2 + j) * 3];
					else {
						switch (it->type) {
						default:
							it->set = j * 100 + extraSetItem[((type * 4 + caveItemDetail) * 2 + j) * 3];
							break;
						case ITEM_NECK:
							it->set = j * 100 + extraSetItem[((type * 4 + caveItemDetail) * 2 + j) * 3 + ((it->detail - caveItemDetail) * 6)];
							break;
						case ITEM_RING:
							it->set = j * 100 + extraSetItem[(((type + 2) * 4 + caveItemDetail) * 2 + j) * 3 + ((it->detail - 12 - caveItemDetail) * 6)];
							break;
						}
					}
				}
				else
					it->set = set - 1;

				//2~4���� �ɼ��� ������ Ȯ���� ����

				j = Random((caveMap == 0 ? 3 : 5)) + 2;
				break;
			case GRADE_EPIC:
				//5~6���� �ɼ��� ����
				j = Random(2) + 5;
				break;
			}

		PREFIXSUFFIX:

			prefix = Random(2) * (j % 2) + j / 2;
			suffix = j - prefix;

			for (i = 0; i < prefix + suffix; i++) {
				//���� �ɼ��� ������ ����
				if (grade == GRADE_SET && i < 2) {
					//if (robinmap >= CAVE_A_1 && it->grade == GRADE_SET)
					//	t = extraSetItem[((type * 4 + caveItemDetail) * 2 + it->set / 100) * 3 + 1 + i + (it->type == ITEM_RING ? 72 : 0)];
					//else
					t = setItem[((itemStartCnt[type] + detail) * 2 + it->set / 100) * 3 + 1 + i];
				}
				else {
					if (i < prefix)
						//접두사
						t = option_prefix[itemEquipSlot[type] * 16 + Random(option_count_prefix[itemEquipSlot[type]])];
					else
						//접미사
						t = option_suffix[itemEquipSlot[type] * 16 + Random(option_count_suffix[itemEquipSlot[type]])];
				}
				//���� �ɼ��� ���� ���±��� ���� �ɼ��� ���?
				for (j = 0; j < i; j++) {
					if (it->option[j][0] == t || (t == SUFFIX_REQUIRE && it->grade == GRADE_SET) ||
						((t >= PREFIX_SWORD_DMG && t <= PREFIX_BOOMERANG_DMG) && (it->option[j][0] >= PREFIX_SWORD_DMG && it->option[j][0] <= PREFIX_BOOMERANG_DMG)) ||
						((t >= SUFFIX_SWORD_DMG && t <= SUFFIX_BOOMERANG_DMG) && (it->option[j][0] >= SUFFIX_SWORD_DMG && it->option[j][0] <= SUFFIX_BOOMERANG_DMG)) ||
						((t >= SUFFIX_FIRE_ATTACK && t <= SUFFIX_DARK_ATTACK) && (it->option[j][0] >= SUFFIX_FIRE_ATTACK && it->option[j][0] <= SUFFIX_DARK_ATTACK))) {
						i--;
						goto END;
					}
				}

				it->option[i][0] = t;

				//���� �ɼ��� �����?����
				switch ((lv - 1) / 10) {
				case 0:
					//1~10 : 하급만
					optionGrade[i] = 0;
					break;
				case 1:
				case 2:
				case 3:
				case 4:
					//50레벨 이하의 아이템은 하급 또는 중급
					optionGrade[i] = Random(40) < (lv - 11) / 10 ? 1 : 0;
					break;
				case 5:
				case 6:
				case 7:
				case 8:
					if (grade == GRADE_RARE)
						//�����?���� ������ �߱޿ɼ�
						optionGrade[i] = 1;
					else
						//중급 또는 상급
						optionGrade[i] = Random(40) < (lv - 51) / 10 ? 2 : 1;
					break;
				default:
					//case 9:
					//case 10:
					//case 11:
					//case 12:
					//case 13:
					//case 14:
					//case 15:
					if (grade == GRADE_RARE)
						//�����?���� ������ �߱޿ɼ�
						optionGrade[i] = 1;
					else
						//레벨 91 이상의 아이템은 무조건 상급
						optionGrade[i] = 2;
					break;
				}

				if (grade == GRADE_SUPERIOR)
					optionGrade[i] = (Random(lv + 50) >= 100 ? 1 : 0);

				if (optionRange[it->option[i][0] * 6 + optionGrade[i] * 2]) {
					//�ɼǰ��� ������ ���Ѵ�.
					it->option[i][1] = optionRange[it->option[i][0] * 6 + optionGrade[i] * 2] + Random(optionRange[it->option[i][0] * 6 + optionGrade[i] * 2 + 1] + 1);
					if (lv > 99)
						it->option[i][1] = Min(250, RoundDiv(it->option[i][1] * (10 + (lv - 90) / 10), 10));
				}
				else {
					//�ɼǰ��� 0�̸� ���� �޸��� ���� �ɼ��̴� �ٽ� ������ ������.
					i--;

					goto END;
				}

				//�迭���� ����Ǿ�� �ϴ� �ɼ��� ���?���� ���������� ���߾ �ɼ��� ����
				switch (it->option[i][0]) {
				case PREFIX_SWORD_DMG:
				case SUFFIX_SWORD_DMG:
					if (type == ITEM_GUN)
						it->option[i][0]++;
					else if (type == ITEM_BOOMERANG)
						it->option[i][0] += 2;
					break;
				case SUFFIX_FIRE_ATTACK:
					it->option[i][0] += Random(5);
					break;
				}

			END:;
			}

			//������ �ɼ��߿� �̸����� �� �ɼ��� ���Ѵ�.


			if (grade < GRADE_SET && grade) {
				if (grade == GRADE_SUPERIOR)
					name_idx1 = Random(prefix + suffix);
				else {
					name_idx1 = Random(prefix);
					name_idx2 = Random(suffix) + prefix;
				}
				if (name_idx1 >= 0) {
					memset(pr, 0, 100);
					t = TEXT_OPTION_PREFIX + it->option[name_idx1][0] * 3 + optionGrade[name_idx1];
					BoundedUtf8::format(pr, "%s", TEXTPTR(t));
				}

				if (name_idx2 >= 0) {
					memset(su, 0, 100);
					t = TEXT_OPTION_PREFIX + it->option[name_idx2][0] * 3 + optionGrade[name_idx2];
					BoundedUtf8::format(su, "%s", TEXTPTR(t));
				}
			}
			else if (grade == GRADE_SET) {
				memset(pr, 0, 100);
				name_idx1 = TEXT_SETNAME_START + (it->set % 100);
				//BoundedUtf8::format(pr, "|q%s:", TEXTPTR(name_idx1));
				BoundedUtf8::format(pr, "|r%s:", TEXTPTR(name_idx1));

				if (caveMap == 0) {
					it->option[prefix + suffix][0] = SUFFIX_REQUIRE;
					it->option[prefix + suffix][1] = 10;
				}
			}
		}
		break;
	case ITEM_GEM:			//보석

		if (grade == GRADE_SET)
			grade = GRADE_RARE;

		if (set)
			t = set - 1;
		else {
			switch (grade) {
			case GRADE_NORMAL:
				t = Random(4);
				break;
			case GRADE_SUPERIOR:
				t = Random(5);
				break;
			case GRADE_RARE:
			case GRADE_EPIC:
				t = Random(TOTALGEMOPTION);
				break;
			}
		}

		t *= 3;

		switch (grade) {
		case GRADE_NORMAL:
			it->option[0][0] = gemOption[t];
			it->option[0][1] = 2;
			break;
		case GRADE_SUPERIOR:
			it->option[0][0] = gemOption[t];
			it->option[0][1] = (it->option[0][0] == SUFFIX_STAT ? 1 : 3);
			break;
		case GRADE_RARE:
		case GRADE_EPIC:
			it->option[0][0] = gemOption[t];
			it->option[0][1] = gemOption[t + (grade == GRADE_RARE ? 1 : 2)];
			break;
		}
		break;
	case ITEM_WASTE:
	case ITEM_IRON:
	case ITEM_LEATHER:
	case ITEM_CLOTH:
	case ITEM_WOOD:
	case ITEM_ESSENCE:
	case ITEM_KEY:
	case ITEM_GOLD:
	case ITEM_NETITEM:
		break;
	case ITEM_RECIPE:
		//레시피류
		memset(pr, 0, 100);
		name_idx1 = TEXT_ITEMNAME_START + GetItemName(it->detail >> 3, it->detail & 0x07, it->grade + 1);
		BoundedUtf8::format(pr, "%s", TEXTPTR(name_idx1));

		//세트 정하기
		if (it->grade == GRADE_RARE) {
			if (set)
				it->set = set - 1;
			else {
				j = Random(2);
				it->set = j * 100 + setItem[((itemStartCnt[it->detail >> 3] + (it->detail & 0x07)) * 2 + j) * 3];
			}
		}
		break;
	}

	//if (robin.map >= CAVE_A_1 && it->set >= 100)
	//	it->set -= 100;

	it->gold = GetItemPrice(it);

	//이름 정하기
	//등급별로 색을 지정한다.
	memset(gr, 0, 3);
	gr[0] = '|';
	gr[1] = (caveMap != 0 && it->grade == GRADE_SET ? 'c' : itemColorText[grade]);

	if (caveMap && (it->type == ITEM_NECK || it->type == ITEM_RING) && it->grade == GRADE_SET)
		it->icon = caveItemAcc[it->detail] + (it->type == ITEM_RING ? 28 : 0);
	else
		it->icon = GetItemIcon(type, detail, grade);

	memset(name, 0, 100);


	if (caveMap != 0 && grade == GRADE_SET && (type == ITEM_RING || type == ITEM_NECK)) {
		t = TEXT_RA1_NECK + it->detail;
	}
	else if (caveMap != 0 && it->grade == GRADE_SET && type < ITEM_NECK)
		t = TEXT_ITEMNAME_START + ((type * 4) + TEXT_RA1_SWORD - TEXT_ITEMNAME_START + caveItemDetail);
	else
		t = TEXT_ITEMNAME_START + GetItemName(type, detail, grade);

	caveItemGrade = false;
	BoundedUtf8::format(name, "%s", TEXTPTR(t));

	if (name_idx2 >= 0) {
		if (name_idx1 >= 0)
			BoundedUtf8::format(it->name, "%s%s %s %s", gr, pr, su, name);
		else
			BoundedUtf8::format(it->name, "%s%s %s", gr, su, name);
	}
	else if (name_idx1 >= 0) {
		if (type == ITEM_RECIPE) {
			BoundedUtf8::format(it->name, "|b%s%s %s", pr, gr, name);
			it->name[1] = itemColorText[grade + 1];
		}
		else {

			if (grade == GRADE_SET)
				BoundedUtf8::format(it->name, "%s%s%s", pr, gr, name);
			else
				BoundedUtf8::format(it->name, "%s%s %s", gr, pr, name);
		}
	}
	else
		BoundedUtf8::format(it->name, "%s%s", gr, name);


	if (caveMap && (it->type == ITEM_RING || it->type == ITEM_NECK) && it->grade == GRADE_SET) {
		it->detail = caveItemAcc[it->detail];
	}
}

void DrawQuickIcon(OBJECT* pObj, int x, int y, float zoom)
{
	int i = (option.hotSlot == true ? 0 : 1);
	int tempX = x;
	int curRandomIdx;

	switch (pObj->hotKey[0].type) {
	case HOTKEY_SKILL:
		//TEST
		//pObj->hotKey[0].random = true;
		//TEST
		//현재 랜덤으로 돌고 있으면
		if (pObj->hotKey[0].random == true) {
			curRandomIdx = pObj->getSkillList[frame % MAXCHARSKILL];

			//TEST
			//curRandomIdx = activeSkillProb[pObj->type][(frame % MAXCHARSKILL) * 2 + 1];

			//TEST
			DrawSkillIcon(skillData[SKILLDATASIZE * curRandomIdx + 5], x + (float)4 * _2X * zoom, y - (float)4 * _2X * zoom, SKILLICONZOOM * zoom);
		}
		else
			DrawSkillIcon(skillData[SKILLDATASIZE * pObj->hotKey[0].idx + 5], x + (float)4 * _2X * zoom, y - (float)4 * _2X * zoom, SKILLICONZOOM * zoom);

		//pObj->hotKey[0].frame = frame % FPS;
		//pObj->hotKey[0].inven = FPS;

		if (pObj->hotKey[0].frame && pObj->hotKey[0].random == false)
			DrawCycle(x + (float)4 * _2X * zoom, y - (float)4 * _2X * zoom, (float)16 * _2X * zoom * SKILLICONZOOM, (float)16 * _2X * zoom * SKILLICONZOOM, pObj->hotKey[0].frame, pObj->hotKey[0].inven, zoom);

		if (pObj->hotKey[0].randomFrame > 0) {
			pObj->hotKey[0].randomFrame--;
			if (pObj->hotKey[0].randomFrame == 0) {
				pObj->hotKey[0].randomFrame = 0;
				pObj->hotKey[0].random = false;//랜덤 취소
				pObj->hotKey[0].frame = pObj->hotKey[0].inven;
			}
		}
		if (pObj->hotKey[0].randomFrame == 0 && pObj->hotKey[0].random == false && pObj->hotKey[0].frame == 0) {
			MemRectFrameThick(x + (float)2 * _2X * zoom, y - (float)2 * _2X * zoom, (float)18 * _2X * zoom * SKILLICONZOOM, (float)18 * _2X * zoom * SKILLICONZOOM, itemColor[frame % 6], 2 * _2X);
			DrawHand(x - (float)4 * _2X * zoom, y + (float)4 * _2X * zoom, robin.playtime / MOTIONDIV, 2.0f * zoom);

			SetRectPoint(x + (float)2 * _2X * zoom, y - (float)2 * _2X * zoom, (float)18 * _2X * zoom * SKILLICONZOOM, (float)18 * _2X * zoom * SKILLICONZOOM, TOUCH_FUNC_HOTKEYPRESS1 + pObj->type);
		}
		break;
	case HOTKEY_ITEM:
		DrawItemIcon(GetItemPtr(ITEMPTR_INVEN + GetInvenIdx(ITEM_WASTE, pObj->hotKey[0].idx, 0)), pObj, x + (float)4 * _2X * zoom, y - (float)4 * _2X * zoom, SKILLICONZOOM * zoom);
		break;
	case HOTKEY_STATUE:
		DrawIcon(GetItemIcon(ITEM_STATUE, pObj->hotKey[0].idx, false), x + (float)4 * _2X * zoom, y - (float)4 * _2X * zoom, SKILLICONZOOM * zoom, false, false, false, true);

		if (pObj->hotKey[0].frame)
			DrawCycle(x + (float)4 * _2X * zoom, y - (float)4 * _2X * zoom, (float)16 * _2X * zoom * SKILLICONZOOM, (float)16 * _2X * zoom * SKILLICONZOOM, pObj->hotKey[0].frame, pObj->hotKey[0].inven, zoom);
		break;
	case HOTKEY_RING:
		DrawItemIcon(&pObj->equip[EQUIP_RING], pObj, x + (float)4 * _2X * zoom, y - (float)4 * _2X * zoom, zoom * SKILLICONZOOM);

		if (pObj->hotKey[0].frame)
			DrawCycle(x + (float)4 * _2X * zoom, y - (float)4 * _2X * zoom, (float)16 * _2X * zoom * SKILLICONZOOM, (float)16 * _2X * zoom * SKILLICONZOOM, pObj->hotKey[0].frame, pObj->hotKey[0].inven, zoom);
		break;
	}

	x = tempX;

	//hotKeyFrame = frame % 10;

	if (hotKeyFrame && hotKeyFrame / 10 < MAXHOTKEY) {
		DrawEffect(EFFECT_SLOT0 + 7 - (hotKeyFrame % 10), x + (float)(20 * _2X + (int)(hotKeyFrame / 10) * 44 * _2X) * zoom, y + (float)(-20 * _2X) * zoom, LEFT, false, zoom);
		hotKeyFrame--;

		if (hotKeyFrame % 10 == 0)
			hotKeyFrame = 0;
	}

}


void DrawQuick(OBJECT* pObj, int x, int y, int status, float zoom)
{
	int i = 0, count = MAXHOTKEY;
	long long upgradePrice;

	int xGap = 0 * _2X;
	int yGap = 4 * _2X;

	//if (drawHandle == MD_PLAY)

	EnemyProfileDraw(x + xGap, y + (float)-2 * _2X * zoom + yGap, pObj->type, false, false, 1.0f * zoom);

	DrawFrame(x + xGap + (float)36 * _2X * zoom, y + yGap, (float)40 * _2X * zoom, (float)40 * _2X * zoom, FRAME_NORMAL);

	if (IsGetHero(GetObjFromPtr(pObj)) == false) {
		DrawLock(getSkillSlotLv[i], x + 4 * _2X * zoom + xGap, y + yGap - (float)5 * _2X * zoom, 1.8f * zoom);
	}
	else if (pObj->hotKey[0].idx == false) {
		CenterText(TEXT_ALPHA_SKILL, x + xGap + (float)36 * _2X * zoom + (float)40 * _2X * zoom / 2, y + yGap - (float)10 * _2X * zoom, 0.8f * zoom);
		CenterText(TEXT_ALPHA_EMPTY, x + xGap + (float)36 * _2X * zoom + (float)40 * _2X * zoom / 2, y + yGap - (float)22 * _2X * zoom, 0.8f * zoom);
		//SetAlpha(32 - Abs(frame / MOTIONDIV % 32 - 16));
		//SetAlpha(32);
	}

	//upgradePrice = 100;
	//SetRectPoint(x + xGap, y + (float)-40 * _2X * zoom + yGap, (float)BUYSMALLBUTTON_X * UPGRADEBUTTONPER * zoom, (float)BUYSMALLBUTTON_Y * UPGRADEBUTTONPER * zoom, TOUCH_FUNC_HOTKEYPRESS1 + i);

	grayScale = 0;
	//else {
	//	DrawBuyButton()
	//}

	//�ϴ� empty�� 
	//if (status)
	//else

	DrawQuickIcon(pObj, x + xGap + (float)36 * _2X * zoom, y + yGap, zoom);
	/*
	if (curMenu == 6 && menuCur == 1) {
		if (count == 5) {
			MemImage(5, 7, 99, 9, x + 2, y + 1, COMMON_IMG);
			DrawArray(IMG_STAR, x + 24, y + 1);
			MemImage(5, 7, 109, 9, x + 94, y + 1, COMMON_IMG);
			MemImageRotate(9, 9, 81, 194, x, y, _E | (Abs(3 - menuFrame % 6) * _1), MY_GrpFactor(imgBuffer[HIT_IMG]), MY_GrpFactor(gScreenBuffer));
			MemImageRotate(9, 9, 81, 194, x + 23, y, _E | (Abs(3 - menuFrame % 6) * _1), MY_GrpFactor(imgBuffer[HIT_IMG]), MY_GrpFactor(gScreenBuffer));
			MemImageRotate(9, 9, 81, 194, x + 4 * 23, y, _E | (Abs(3 - menuFrame % 6) * _1), MY_GrpFactor(imgBuffer[HIT_IMG]), MY_GrpFactor(gScreenBuffer));
		}
		else {
			DrawArray(IMG_STAR, x + 1, y + 1);
			MemImageRotate(9, 9, 81, 194, x, y, _E | (Abs(3 - menuFrame % 6) * _1), MY_GrpFactor(imgBuffer[HIT_IMG]), MY_GrpFactor(gScreenBuffer));
		}

		SetAlpha(16);

		if (robin.hotKey[2].type)
			MemRect(x + 8 + 23 * (count == 5 ? 2 : 1), y + 1, 16, 16, 0x000000);

		if (robin.hotKey[3].type && count == 5)
			MemRect(x + 8 + 23 * (count == 5 ? 3 : 2), y + 1, 16, 16, 0x000000);

		SetAlpha(32);
	}
	else {
		if (count == 5) {
			MemImage(5, 7, 99, 9, x + 2, y + 1, COMMON_IMG);
			DrawArray(IMG_STAR, x + 24, y + 1);
			DrawArray(IMG_ZERO, x + 48, y + 1);
			DrawArray(IMG_POUND, x + 70, y + 1);
			MemImage(5, 7, 109, 9, x + 94, y + 1, COMMON_IMG);
		}
		else {
			DrawArray(IMG_STAR, x + 1, y + 1);
			DrawArray(IMG_ZERO, x + 25, y + 1);
			DrawArray(IMG_POUND, x + 47, y + 1);
		}

		if (status) {
			for (i = 0; i < count; i++)
				//hit.bmp
				MemImageRotate(9, 9, 81, 194, x + i * 23, y, _E | (Abs(3 - menuFrame % 6) * _1), MY_GrpFactor(imgBuffer[HIT_IMG]), MY_GrpFactor(gScreenBuffer));
		}
	}

	if (hotKeyFrame && hotKeyFrame / 10 < 5) {
		DrawEffect(EFFECT_SLOT0 + 7 - (hotKeyFrame % 10), x + 16 + (count == 3 ? -23 : 0) + hotKeyFrame / 10 * 23, y + 9, 0, 1);
		hotKeyFrame--;

		if (hotKeyFrame % 10 == 0)
			hotKeyFrame = 0;
	}
	*/
}

void InventoryDraw(OBJECT* pObj, int x, int y, float zoom)
{
	int i;
	int divide = 8;//4단위로 나누라는것
	int yGap = ITEMICONSIZE * 2 + 20 * _2X;
	float plusX = (float)(12 * _2X + 1.5f * 36 * _2X) * zoom;
	float plusY = (float)(-16 * _2X) * zoom;
	const signed short* usPtr;

	//프로필 사진 그려주기
	EnemyProfileDraw(x, y - (float)4 * _2X * zoom, GetObjFromPtr(pObj), false, pObj->lv, 1.5f * zoom);

	//프레임 잡아주기
	DrawFrame(x + (float)1.5f * 36 * _2X * zoom, y + (float)0 * _2X * zoom, (float)(34 * 3 * _2X + 20 * _2X) * zoom, (float)(yGap * 2 + 0 * _2X) * zoom, FRAME_NORMAL);
	
	//현재 장비

	for (i = EQUIP_NECK - 1; i >= 0; i--) {
		usPtr = &equipSlotPos[i * 4];

		DrawEmptyBox(x + plusX + (float)*(usPtr + 2) * zoom, y + plusY + (float)*(usPtr + 3) * zoom, (float)16 * _2X * zoom * 2, (float)16 * _2X * zoom * 2);
		DrawArray(*(usPtr + 1), x + plusX + (float)*(usPtr + 2) * zoom + (float)4 * _2X * zoom, y + plusY + (float)*(usPtr + 3) * zoom - (float)4 * _2X * zoom, zoom * 2);

		if (pObj->equip[*usPtr].type < EMPTY) {
			if (pObj->equipImg[*usPtr] == 0)
				grayScale = 20;

			DrawItemIcon(&pObj->equip[*usPtr], pObj, x + plusX + (float)*(usPtr + 2) * zoom, y + plusY + (float)*(usPtr + 3) * zoom, zoom * 2);

			MemRectFrameThick(x + plusX + (float)*(usPtr + 2) * zoom - (float)2 * _2X * zoom, y + plusY + (float)*(usPtr + 3) * zoom + (float)2 * _2X * zoom, (float)(ITEMICONSIZE * 2 + 4 * _2X) * zoom, (float)(ITEMICONSIZE * 2 + 4 * _2X) * zoom, itemColor[pObj->equip[*usPtr].grade], (float)1 * _2X * zoom);

			//if (*usPtr == EQUIP_RING && pObj->equip[EQUIP_RING].cooldown)

			if (pObj->equipImg[*usPtr] == 0) {
				grayScale = 0;
				SetAlpha(8);
				MemRect(x + plusX + (float)*(usPtr + 2) * zoom, y + plusY + (float)*(usPtr + 3) * zoom, (float)16 * _2X * 2 * zoom, (float)16 * _2X * 2 * zoom, 0xFF0000);
				SetAlpha(32);
			}

			SetRectPoint(x + plusX + (float)*(usPtr + 2) * zoom, y + plusY + (float)*(usPtr + 3) * zoom, (float)16 * _2X * zoom * 2, (float)16 * _2X * zoom * 2, TOUCH_FUNC_EQUIPDETAIL + i);
		}

		if (hotKeyFrame && hotKeyFrame / 10 == *usPtr + 10) {
			DrawEffect(EFFECT_SLOT0 + 7 - (hotKeyFrame % 10), x + plusX + (float)*(usPtr + 2) * zoom + (float)8 * _2X * 2 * zoom, y + plusY + (float)*(usPtr + 3) * zoom - (float)8 * _2X * 2 * zoom, LEFT, false, zoom);
			hotKeyFrame--;

			if (hotKeyFrame % 10 == 0)
				hotKeyFrame = 0;
		}
	}

	//���� ����

	//���� �����?������ �ִ� ����
}

int MakeItemType(int seed)
{
	int i;
	int maxType = 0;
	int type;
	//if (seed > 350 - Min(50, UpDiv(ao[PLAYER].ps[PS_LUCK], 20)))
	//	seed = Random(20);
	for (i = ROBIN; i < TOTALCHAR; i++)
		if (IsGetHero(i) == true)
			maxType++;
	type = Random(maxType);

	//10% 확률로 장비
	if (seed < 167)
		return ITEM_SWORD + type;
	//10% 확률로 뚜껑
	else if (seed < 334)
		return ITEM_HELM + type;
	//10% Ȯ���� ����
	else if (seed < 501)
		return ITEM_ARMOR + type;
	//10% 확률로 장갑
	else if (seed < 668)
		return ITEM_GUNTLET + type;
	//10% 확률로 바지
	else if (seed < 835)
		return ITEM_KILT + type;
	//10% Ȯ���� �Ź�
	else //if (seed < 900)
		return ITEM_GREAVES + type;
	//10% 확률로 목걸이
	//else if (seed < 950)
	//	return ITEM_NECK;
	//10% 확률로 반지
	//else //if (seed < 800)
	//	return ITEM_RING;
	//1% 확률로 하트
	//else if (seed < 810)
	//	return ITEM_HEART;
	//4% Ȯ���� ����Ʈ ������
	//else if (seed < 850)
	//	return ITEM_QUEST;
	//15% 확률로 골드
	//else
	//	return ITEM_GOLD;
}

int MakeItemLevel(int type, int lv)
{
	int rt;

	if (type < ITEM_WASTE || type == ITEM_RECIPE)
		rt = Max(1, lv - 10 + Random(15 + Min(15, UpDiv(ao[PLAYER].ps[PS_LUCK], 20))));
	else
		rt = 1;

	if (rt <= 0)
		return 1;
	else if (rt > 98)
		return 99;
	else
		return rt;
}

//드롭 아이템의 티어/레벨을 정할 때 쓰는 기준 레벨.
//MakeItemDetail()은 lv / 10을 티어 인덱스로 쓰는데, 여기에 플레이어 레벨을 그대로 넣으면
//성을 진행하지 않고 레벨만 올려도 최상위 티어가 나온다. 드롭의 품질은 성 진행도를 따라야 하므로
//성 번호를 기존 1~99 레벨 눈금으로 환산해서 넘긴다. 마지막 성이 99가 된다.
int GetDropLv(void)
{
	int castle = robin.castle;

	if (castle < 0)
		castle = 0;
	else if (castle > gTotalCastle - 1)
		castle = gTotalCastle - 1;

	return castle * 99 / (gTotalCastle - 1);
}

int MakeItemDetail(int type, int lv)
{
	int r;
	int rand = Random(10000);

	switch (type) {
	default:
		//������ ������ ���� �⺻ Ÿ���� ��������.
		r = Min(itemTypeCnt[type], lv / 10);

		if (Random(100) < 50)
			return r;
		else {
			switch (r) {
			default:
				return 0;
			case 2:
				return 1 - Proc(proc1, 1);
			case 3:
				return 2 - Proc(proc2, 2);
			case 4:
				return 3 - Proc(proc3, 3);
			case 5:
				return 4 - Proc(proc4, 4);
			case 6:
				return 5 - Proc(proc5, 5);
			case 7:
				return 6 - Proc(proc6, 6);
			case 8:
				return 7 - Proc(proc7, 7);
			case 9:
				return 8 - Proc(proc8, 8);
			case 10:
				return 9 - Proc(proc9, 9);
			case 11:
				return 10 - Proc(proc10, 10);
			case 12:
				return 11 - Proc(proc11, 11);
			case 13:
				return 12 - Proc(proc12, 12);
			case 14:
				return 13 - Proc(proc13, 13);
			case 15:
				return 14 - Proc(proc14, 14);
			case 16:
				return 15 - Proc(proc15, 15);
			case 17:
				return 16 - Proc(proc16, 16);
			case 18:
				return 17 - Proc(proc17, 17);
			case 19:
				return 18 - Proc(proc18, 18);
			case 20:
				return 19 - Proc(proc19, 19);
			case 21:
				return 20 - Proc(proc20, 20);
			case 22:
				return 21 - Proc(proc21, 21);
			case 23:
				return 22 - Proc(proc22, 22);
			case 24:
				return 23 - Proc(proc23, 23);
			case 25:
				return 24 - Proc(proc24, 24);
			case 26:
				return 25 - Proc(proc25, 25);
			case 27:
				return 26 - Proc(proc26, 26);
			case 28:
				return 27 - Proc(proc27, 27);
			case 29:
				return 28 - Proc(proc28, 28);
			case 30:
				return 29 - Proc(proc29, 29);
			case 31:
				return 30 - Proc(proc30, 30);
			case 32:
				return 31 - Proc(proc31, 31);
			case 33:
				return 32 - Proc(proc32, 32);
			case 34:
				return 33 - Proc(proc33, 33);
			case 35:
				return 34 - Proc(proc34, 34);
			}
		}
		break;
	case ITEM_NECK:
		r = Random(TOTAL_NECK);
		return r;
	case ITEM_RING:
		r = Random(TOTAL_RING);
		return r;
	case ITEM_GEM:
		return Random(TOTAL_GEM);
	case ITEM_WASTE:
		r = wasteDrop[Random(59) / 2];

		if (r >= ITEM_WASTE_FIRESTONE)
			r += Random(5);

		return r;
	case ITEM_IRON:
	case ITEM_LEATHER:
	case ITEM_CLOTH:
	case ITEM_WOOD:
		//재료들
		return Min(7, lv / 12);
	case ITEM_RECIPE:
		//레시피의 종류를 결정
		r = MakeItemType(Random(ITEM_NECK));

		return (r << 3) + MakeItemDetail(r, lv + 10);
	case ITEM_ESSENCE:
		return Random(TOTAL_ESSENCE);
	case ITEM_QUEST:
	case ITEM_NETITEM:
	case ITEM_GOLD:
	case ITEM_KEY:
	case ITEM_STATUE:
		return 0;
	}
}

int MakeItemGrade(int type, int lv, int detail)
{
	int basis = Random(10000);
	int rt = 0;

	switch (type) {
	default:
		//장비의 등급
		//일반 : 80%
		//고급 : 16%
		//희귀 : 3%
		//세트 : 0.89%
		//���� : 0.1%
		//전설 : 0.01%
		if (basis < (8000 - ao[PLAYER].ps[PS_LUCK] * 5))
			rt = GRADE_NORMAL;
		else if (basis < (9600 - ao[PLAYER].ps[PS_LUCK]))
			rt = GRADE_SUPERIOR;
		else if (basis < (9900 - ao[PLAYER].ps[PS_LUCK] / 2))
			rt = GRADE_RARE;
		else if (basis < (9989 - ao[PLAYER].ps[PS_LUCK] / 20))
			rt = GRADE_SET;
		else if (basis < (9999 - ao[PLAYER].ps[PS_LUCK] / 250))
			rt = GRADE_EPIC;
		else
			rt = GRADE_LEGEND;

		return enchantGrade[itemDataOrder[detail * TOTALGRADE + rt]];
	case ITEM_NECK:
	case ITEM_RING:
		//악세사리의 등급
		//일반 : 80%
		//고급 : 16%
		//희귀 : 3%
		//세트 : 0.9%
		//���� : 0.1%
		if (basis < (8000 - ao[PLAYER].ps[PS_LUCK] * 5))
			return GRADE_NORMAL;
		else if (basis < (9600 - ao[PLAYER].ps[PS_LUCK]))
			return GRADE_SUPERIOR;
		else if (basis < (9900 - ao[PLAYER].ps[PS_LUCK] / 2))
			return GRADE_RARE;
		else if (basis < (9990 - ao[PLAYER].ps[PS_LUCK] / 20))
			return GRADE_SET;
		else
			return GRADE_EPIC;
		break;
	case ITEM_GEM:
		//보석의 등급
		//고급 : 80%
		//���?: 18% : 30���� �̻� ���� ���?
		//���� : 2% : 60���� �̻� ���� ���?
		if (basis < (8000 - ao[PLAYER].ps[PS_LUCK] * 5) || lv < 30)
			return GRADE_SUPERIOR;
		else if (basis < (9800 - ao[PLAYER].ps[PS_LUCK] / 2) || lv < 60)
			return GRADE_RARE;
		else
			return GRADE_EPIC;
	case ITEM_WASTE:
	case ITEM_IRON:
	case ITEM_LEATHER:
	case ITEM_CLOTH:
	case ITEM_WOOD:
	case ITEM_ESSENCE:
	case ITEM_QUEST:
	case ITEM_NETITEM:
	case ITEM_GOLD:
	case ITEM_KEY:
	case ITEM_STATUE:
		return GRADE_NORMAL;
	case ITEM_RECIPE:
		//조합서의 등급
		//일반 : 80%
		//고급 : 15%
		//희귀 : 4%
		//세트 : 1%
		if (basis < (8000 - ao[PLAYER].ps[PS_LUCK] * 3))
			rt = GRADE_NORMAL;
		else if (basis < (9500 - ao[PLAYER].ps[PS_LUCK]))
			rt = GRADE_SUPERIOR;
		else if (basis < (9900 - ao[PLAYER].ps[PS_LUCK] / 2))
			rt = GRADE_RARE;
		else
			rt = GRADE_SET;


		//�������� ���� �������� ��Ʈ�� ���?�����ش�.
		if (rt == GRADE_SET && (detail & 0x07) < 2)
			rt = GRADE_RARE;

		return rt;
	}
}

int MakeItemValue(int type, int detail, int grade, int lv)
{
	int rt;

	//�̰����� ������ �뷱�� ����
	switch (type) {
#ifdef NECKRING_8STAR
	case ITEM_NECK:
		rt = neckOptionStatValue[detail * 220 + itemLevelLimit[grade * 2 + 1]];
		break;
#else
	case ITEM_NECK:
		rt = neckOption[detail * NECKOPTIONDATASIZE + Min(3, grade) + 2];
		break;
#endif
	case ITEM_RING:
		//rt = ringOption[detail * RINGOPTIONDATASIZE + 1] * lv / 10 + ringOption[detail * RINGOPTIONDATASIZE];
#ifdef NECKRING_8STAR
		rt = ringOptionStatValue[detail * 220 + itemLevelLimit[grade * 2 + 1]];
#else
		rt = ringOption[detail * RINGOPTIONDATASIZE];
#endif
		break;
	case ITEM_SWORD:
	case ITEM_GUN:
	case ITEM_BOOMERANG:
	default:
		rt = itemValue[itemStartCnt[type] + detail];
		break;
	}

#ifdef GRADEPOW
	rt = RoundDiv(rt * gradeRatio[grade], 100);
#endif

	return rt;
}

//itemUpgradeValue의 detail 축은 장비군마다 0~7 단계다. 로빈 검만 외형이
//0~35로 세분되어 있으므로 검 외형 세 칸을 능력치 한 단계로 환산한다.
int GetItemUpgradeValue(int type, int detail, int grade, int lv)
{
	if (type < 0 || type >= ITEM_NECK)
		return 0;

	if (type == ITEM_SWORD)
		detail /= 3;

	detail = Max(0, Min(TOTAL_COLLECTIONS - 1, detail));
	lv = Max(0, Min(ITEMMAXLEVEL, lv));

	//실제 표 크기는 18종 * 24 detail * 6 level이다. grade 축은 존재하지 않는다.
	//예전 식은 grade를 끼워 넣어 detail이 커질수록 다음 장비군/배열 밖을 읽었다.
	(void)grade;
	return itemUpgradeValue[type * TOTAL_COLLECTIONS * (ITEMMAXLEVEL + 1)
		+ detail * (ITEMMAXLEVEL + 1) + lv];
}

int MakeItemId(void)
{
	//아이템 고유 아이디를 넣어준다.
	//고유 아이디 관련 값 : 밀리세컨, 전화번호, 방번호, 아이템 x, y위치
	//0xAAABCDEF
	//AAA : 밀리세컨값
	//B : 전화번호 국번 % 256
	//C : 전화번호 뒷자리 % 256
	//D : 방번호 % 16
#ifdef DEBUG
	if (drawHandle == MD_SIMUL)
		return 1111111111;
#endif

    static int last=0;
    int candidate=(int)(MC_knlCurrentTime()&0x7FFFFFFF);
    if(candidate<=last)candidate=last==0x7FFFFFFF?1:last+1;
    if(candidate<=0)candidate=1;
    for(;;){
        bool used=false;
        for(int i=0;i<GetMaxInven()&&!used;++i)used=robin.inven[i].type!=EMPTY&&robin.inven[i].id==candidate;
        for(int h=0;h<TOTALCHAR&&!used;++h)for(int e=0;e<TOTALEQUIP&&!used;++e)used=robin.charData[h].equip[e].type!=EMPTY&&robin.charData[h].equip[e].id==candidate;
        if(!used){last=candidate;return candidate;}
        candidate=candidate==0x7FFFFFFF?1:candidate+1;
    }
}

void EnsureEquipmentInstanceIds(void)
{
 bool changed=false;
 for(int i=0;i<GetMaxInven();++i){auto& owned=robin.inven[i];if(owned.type==EMPTY||!IsEquipItemType(owned.type)||owned.count<=0||owned.id)continue;
  const long long id=MakeItemId();
  owned.id=id;changed=true;
 }
 // hero_equip stores only the legacy basic fields. Restore the full owned
 // instance by its saved identity; old saves may be matched only when unique.
 for(int h=0;h<TOTALCHAR;++h)for(int slot=0;slot<TOTALEQUIP;++slot){auto& worn=robin.charData[h].equip[slot];if(worn.type==EMPTY)continue;int match=-1;
  for(int i=0;i<GetMaxInven();++i){const auto& owned=robin.inven[i];if(owned.count<=0||owned.type!=worn.type)continue;
   const bool fits=worn.id?owned.id==worn.id:(owned.detail==worn.detail&&owned.grade==worn.grade&&owned.lv==worn.lv&&owned.cooldown==worn.cooldown);
   if(!fits)continue;if(match>=0){match=-1;break;}match=i;
  }
  if(match>=0&&memcmp(&worn,&robin.inven[match],sizeof(ITEM))){worn=robin.inven[match];changed=true;}
 }
 if(changed){UiAttentionInvalidate();NetMarkDirty();}
}

//---- 재료로 쓸 수 있는가 ----
//
//세는 쪽(메뉴의 "같은 장비 N / 3")과 합치는 쪽이 규칙을 따로 들고 있었다.
//메뉴는 창고의 같은 것을 전부 셌고, 여기서는 착용 중 · 잠금 · 전설을
//뺐다. 그래서 "3 / 3" 이라 적어 놓고 눌러도 아무 일이 없었다.
//
//판에 한 번 들어갔다 오면 더 심해진다. 가방에 실은 것이 전부 몸에 입혀
//지므로(GridWearLoadout), 창고의 거의 모든 장비가 "착용 중" 이 된다.
//
//두 쪽이 이 함수 하나를 본다.
int EquipmentMergeTarget(const ITEM* it){
 if(!it||it->type>=ITEM_NECK||!IsEquipItemType(it->type)||it->type+1>=itemStartCnt_COUNT)return -1;
 const int count=itemStartCnt[it->type+1]-itemStartCnt[it->type],star=GetItemStar(it->type,it->detail,0);
 if(it->detail>=count)return -1;
 for(int d=it->detail+1;d<count;++d){const int next=GetItemStar(it->type,d,0);if(next>=star&&next<=star+1)return d;}
 return -1;
}
int EquipmentMergeRequired(const ITEM* it){const int d=EquipmentMergeTarget(it);if(d<0)return 0;
 const int star=GetItemStar(it->type,it->detail,0);return GetItemStar(it->type,d,0)>star?Min(6,star+1):2;
}
long long EquipmentMergeGold(const ITEM* it){const int d=EquipmentMergeTarget(it);if(d<0)return 0;
 const int star=GetItemStar(it->type,it->detail,0);return 50LL*star*star*(1+it->detail/5)*(GetItemStar(it->type,d,0)>star?4:1);
}
int EquipmentMergeMaterial(const ITEM* it,int which){const int d=EquipmentMergeTarget(it);if(d<0)return 0;
 const int star=GetItemStar(it->type,it->detail,0),next=GetItemStar(it->type,d,0);if(next==star)return 0;
 return which==0?(next==5?10:0):which==1?(next==6?20:0):which==2?(next==6?3:0):0;
}
bool ItemMergeUsable(const ITEM* it){return it&&it->type!=EMPTY&&it->count>0&&!it->locked&&EquipmentMergeTarget(it)>=0;}
static void ConsumeMergeMaterial(int type,int detail,int count){
 for(int i=0;i<GetMaxInven()&&count>0;++i){auto& it=robin.inven[i];if(it.type!=type||it.detail!=detail||it.grade!=0)continue;
 const int use=Min(count,Max(1,it.count));count-=use;it.count=Max(1,it.count)-use;if(!it.count){it={};it.type=EMPTY;if(robin.count)--robin.count;}}
}

#include "MaterialEconomyRuntime.inc"
int MergeItemsBest(void)
{
	int best = 0;

	for (int i = 0; i < GetMaxInven(); i++) {
		const ITEM* head = &robin.inven[i];
		int cnt = 0;

		if (!ItemMergeUsable(head))
			continue;

		for (int k = 0; k < GetMaxInven(); k++) {
			const ITEM* it = &robin.inven[k];

			if (it->type == head->type && it->detail == head->detail
				&& it->grade == head->grade && ItemMergeUsable(it))
				cnt++;
		}

		if (cnt > best)
			best = cnt;
	}

	return best;
}

int MergeItems(bool doMerge)
{
 const auto plan=BuildEquipmentMergePlan();
 if(!plan.ready)return 0;
 if(!doMerge)return 1;
 if(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT)return 0;
 int done=0;
 for(const auto& operation:plan.steps){
  ITEM* head=&robin.inven[operation.indices.front()];
  const int needed=(int)operation.indices.size();int found[6];
  for(int k=0;k<needed;++k)found[k]=operation.indices[k];
  robin.gold-=operation.gold;
  ConsumeMergeMaterial(ITEM_IRON,5,operation.materials[0]);
  ConsumeMergeMaterial(ITEM_IRON,6,operation.materials[1]);
  ConsumeMergeMaterial(ITEM_ESSENCE,18,operation.materials[2]);
  ++done;

			//재료를 비우고, 첫 칸에 한 등급 위를 새로 만든다.
			const int type = head->type;
			const int detail = EquipmentMergeTarget(head);
            const int grade = 0;
            int enhancement=0;for(int k=0;k<needed;++k)enhancement=Max(enhancement,(int)robin.inven[found[k]].cooldown);
            const int lv = Max(1, (int)head->lv);
            // Every consumed equipped instance is replaced by the new physical card.
			bool wornAt[TOTALPLAYER][TOTALEQUIP] = {};

			for (int k = 0; k < needed; k++) {
				const long long id = robin.inven[found[k]].id;

				for (int h = 0; h < TOTALPLAYER; h++)
					for (int e = 0; e < TOTALEQUIP; e++) {
						if (robin.charData[h].equip[e].type != EMPTY
							&& robin.charData[h].equip[e].id == id)
							wornAt[h][e] = true;

						if (ao[h].equip[e].type != EMPTY
							&& ao[h].equip[e].id == id)
							wornAt[h][e] = true;
					}
			}

			for (int k = 1; k < needed; k++) {
				//마지막 재료 하나는 남긴다.
				memset(&robin.inven[found[k]], 0, sizeof(ITEM));
				robin.inven[found[k]].type = EMPTY;

				if (robin.count > 0)
					robin.count--;
			}

			MakeItem(head, type, lv, grade, detail, EMPTY);
			head->count = 1; // One owned result, independent of MakeItem's socket defaults.
			head->id = MakeItemId();
			head->seen = false;head->cooldown=(unsigned short)enhancement;robin.equipGet[itemStartCnt[type]+detail]=true;

			//---- 그 자리에 결과를 입힌다 ----
			//
			//칸이 맞는 자리에만 넣는다. 셋 중 둘이 서로 다른 히어로의 같은
			//부위였다면 둘 다 새 것을 낀다 - 물건은 하나지만 창고의 한 점을
			//여럿이 쓰는 것은 원래 이 게임의 규칙이다(같은 id 로 비교한다).
			bool refreshed[TOTALPLAYER] = {};

			for (int h = 0; h < TOTALPLAYER; h++)
				for (int e = 0; e < TOTALEQUIP; e++) {
					if (!wornAt[h][e])
						continue;

					robin.charData[h].equip[e] = *head;
					ao[h].equip[e] = *head;
					refreshed[h] = true;
				}

			//끼고 있던 자리에 새 물건을 넣었으면 능력치와 코스튬 그림(equipImg)을
			//바로 다시 센다. 전에는 안 셌다 - 장비 창의 칸은 새 물건인데 몸은
			//옛 물건을 입고 있었고, 공격력도 옛 값(또는 0)으로 남았다.
			for (int h = 0; h < TOTALPLAYER; h++)
				if (refreshed[h] && ao[h].type >= ROBIN && ao[h].type < TOTALCHAR)
					RefreshStat(&ao[h]);
        AccountUpgradeAward(AccountUpgrade::Equipment,GetItemStar(head->type,head->detail,head->grade),enhancement,u8"장비 합성 완료",u8"상위 장비를 획득했습니다");
	}

	if(doMerge&&done){SaveGame();NetCheckpoint();}
	return done;
}

EquipmentMergePlan BuildEquipmentMergePlan(){
 EquipmentMergePlan plan;plan.fingerprint=1469598103934665603ULL;
 const auto hash=[&](long long value){plan.fingerprint^=(unsigned long long)value;plan.fingerprint*=1099511628211ULL;};
 std::vector<ITEM> items(GetMaxInven());for(int i=0;i<(int)items.size();++i){items[i]=robin.inven[i];const auto& it=items[i];hash(it.type);hash(it.detail);hash(it.grade);hash(it.id);hash(it.lv);hash(it.cooldown);hash(it.locked);hash(it.count);}
 int materials[3]={GetItemCount(ITEM_IRON,5,0),GetItemCount(ITEM_IRON,6,0),GetItemCount(ITEM_ESSENCE,18,0)};
 hash(robin.gold);for(int n:materials)hash(n);
 EquipmentMergeStep blocked;bool hasBlocked=false,again=true;
 while(again){again=false;for(int i=0;i<(int)items.size();++i){auto& head=items[i];if(!ItemMergeUsable(&head))continue;
  const int needed=EquipmentMergeRequired(&head);EquipmentMergeStep step;
  for(int j=i;j<(int)items.size()&&(int)step.indices.size()<needed;++j)if(items[j].type==head.type&&items[j].detail==head.detail&&items[j].grade==head.grade&&ItemMergeUsable(&items[j])){step.indices.push_back(j);step.inputs.push_back(items[j]);}
  if((int)step.indices.size()<needed)continue;
  step.gold=EquipmentMergeGold(&head);step.output=head;step.output.detail=EquipmentMergeTarget(&head);step.output.grade=0;step.output.count=1;step.output.lv=Max(1,(int)head.lv);
  for(const auto& it:step.inputs)step.output.cooldown=Max(step.output.cooldown,it.cooldown);
  bool available=step.gold<=robin.gold-plan.gold;
  for(int m=0;m<3;++m){step.materials[m]=EquipmentMergeMaterial(&head,m);available=available&&materials[m]>=step.materials[m];}
  if(!available){if(!hasBlocked){blocked=step;hasBlocked=true;}continue;}
  for(int m=0;m<3;++m){materials[m]-=step.materials[m];plan.materials[m]+=step.materials[m];}
  plan.gold+=step.gold;plan.steps.push_back(step);
  for(int n=1;n<needed;++n)items[step.indices[n]].type=EMPTY;
  head=step.output;again=true;break;
 }}
 plan.ready=!plan.steps.empty();
 // Even an unaffordable recipe explains which cards and resources are needed.
 if(!plan.ready&&hasBlocked){plan.steps.push_back(blocked);plan.gold=blocked.gold;for(int m=0;m<3;++m)plan.materials[m]=blocked.materials[m];}
 return plan;
}
int EquipmentMergePreview(long long& gold){const auto plan=BuildEquipmentMergePlan();gold=plan.ready?plan.gold:0;return plan.ready?(int)plan.steps.size():0;}

//---- 일반 등급 일괄 판매 ----
//
//가방이 좁은데 일반 등급이 계속 쌓인다. 한 점씩 팔면 손이 남아나지
//않으므로 한 번에 턴다.
//
//파는 값은 그 장비의 값(gold)의 절반이다. 되사기가 없으므로 반값이면
//"버리기보다는 낫다" 정도가 된다.
//
//착용 중인 것은 건드리지 않는다. 판 뒤에 빈손이 되면 안 된다.
bool EquipmentCanSell(int index){
 if(index<0||index>=GetMaxInven())return false;const ITEM& it=robin.inven[index];
 if(it.type==EMPTY||!IsEquipItemType(it.type)||it.grade!=GRADE_NORMAL||it.locked||it.count<=0||it.id<=0)return false;
 for(int h=0;h<TOTALCHAR;++h)for(int e=0;e<TOTALEQUIP;++e)
  if((ao[h].equip[e].type!=EMPTY&&ao[h].equip[e].id==it.id)||(robin.charData[h].equip[e].type!=EMPTY&&robin.charData[h].equip[e].id==it.id))return false;
 return true;
}
long long EquipmentSaleUnitGold(const ITEM* it){return it&&IsEquipItemType(it->type)?BalancePacing::equipmentSaleGold(GetItemStar(it->type,it->detail,it->grade)):0;}
long long EquipmentSaleQuote(long long* quantity){
 long long gold=0,count=0;for(int n=0;n<GetMaxInven();++n)if(EquipmentCanSell(n)){const ITEM& it=robin.inven[n];count+=it.count;gold+=EquipmentSaleUnitGold(&it)*it.count;}
 if(quantity)*quantity=count;return gold;
}
long long SellNormalItems(void)
{
	const long long got=EquipmentSaleQuote();
	if(got<=0||robin.gold>GOLD_MAX-got||(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT))return 0;

	for (int i = 0; i < GetMaxInven(); i++) {
		ITEM* it = &robin.inven[i];
		if(!EquipmentCanSell(i))continue;
		memset(it, 0, sizeof(ITEM));
		it->type = EMPTY;

		if (robin.count > 0)
			robin.count--;
	}

	if (got > 0)
		UiAttentionInvalidate();
	if (got > 0)
		GetItem(ITEM_GOLD, false, false, false, got, false);

	return got;
}

//---- 잠금 ----
//
//아끼는 장비에 자물쇠를 건다. 일괄 판매와 합성이 이 표시를 보고 건너뛴다.
//장착 중인 것은 어차피 빠지므로 따로 걸 필요가 없다.
void ItemToggleLock(int invenIdx)
{
	if (invenIdx < 0 || invenIdx >= GetMaxInven())
		return;

	ITEM* it = &robin.inven[invenIdx];

	if (it->type == EMPTY || IsEquipItemType(it->type) == false)
		return;

	it->locked = !it->locked;
 UiAttentionInvalidate();SaveGame();
}

//---- 성 파츠가 주는 값 ----
//
//지금 성의 요소 중에서 그 종류인 것을 모아 더한다. 성마다 요소 이름이
//다르므로(창고 · 보물창고 · 보물고) 이름이 아니라 종류로 찾아야 한다.
//
//쓰는 쪽은 이 한 줄만 부르면 된다. 어느 성에서 무엇이 그 값을 올리는지는
//표(CastlePartData.h)가 혼자 안다.
int CastleBonusOf(int effectType)
{
	if(gSavedDefenseContext)return 0; // Retired raw castlePartLv is not part of server saves.
	int sum = 0;

	for (int i = 0; i < CastlePartCnt(robin.castle); i++) {
		const CastlePartInfo* p = CastlePartAt(robin.castle, i);

		if (p && p->effectType == effectType)
			sum += CastlePartBonus(robin.castle, i, robin.castlePartLv[i]);
	}

	return sum;
}

int CastleEffectiveRoomBonus(const CastleMenuModel::Progress& p,int c,int effect){
 if(gSavedDefenseContext)return gSavedDefenseContext->room(effect);
 if(&p!=&robin.castleProgress||c!=robin.castle||robin.castleRepair.version!=1||robin.castleRepair.castle!=c)return CastleRoomGrowth::Bonus(p,c,effect);
 if(p.version<4||!CastleMenuModel::Owned(p,c))return 0;
 int total=CastleMenuModel::RoomCarry(p,effect);
 for(int r=0;r<CastleRoomGrowth::Count(c);++r)if(CastleRoomGrowth::Room(c,r).effect==effect){
 const int value=CastleRoomGrowth::Value(c,r,CastleMenuModel::ActualRoomLevel(p,c,r));
 total+=CastleRepair::effect(robin.castleRepair,r,value);}
 return total;
}
int CastleEffectiveCrewBonus(const CastleMenuModel::Progress& p,int c,int role){return CastleEffectiveRoomBonus(p,c,CastleRoomGrowth::AllCrew)+(role>=0&&role<4?CastleEffectiveRoomBonus(p,c,CastleRoomGrowth::CommandCrew+role):0);}
void CastleRepairUpdate(){
 auto& s=robin.castleRepair;
 // Older preview builds shared the starter ownership slot with the raid day counter.
 if(robin.progression[29]>1){s.raidProofDay=robin.progression[29];robin.progression[29]=0;}
 CastleRepair::normalize(s,robin.castle);
 if(s.materialIncomeTs<=0)s.materialIncomeTs=robin.castleIncomeTs>0?robin.castleIncomeTs:MC_knlCurrentTimeStamp();
 for(int r=CastleMenuModel::ActualRoomCount(robin.castle);r<CastleRepair::Turret;++r){s.damage[r]=0;s.until[r]=0;}bool changed=false;const auto now=MC_knlCurrentTimeStamp();
 long long deadline=now;for(auto t:s.until)if(t>0&&t<=now){changed=true;deadline=Min(deadline,(long long)t);}
 if(changed){
  const auto oldRate=CastleIncomePerHour(),oldCap=CastleIncomeCap();const int oldInterval=CastleEnergyRecoverySeconds();
  CastleRepair::settle(s,now);const auto rate=CastleIncomePerHour(),cap=CastleIncomeCap();const int interval=CastleEnergyRecoverySeconds();
  if((rate!=oldRate||cap!=oldCap)&&robin.castleIncomeTs>0&&robin.castleIncomeTs<=now){
   const long long begin=Max((long long)robin.castleIncomeTs,(long long)now-INCOME_MAX_SEC),split=Max(begin,Min((long long)now,deadline));
   const long long held=Max(0LL,robin.castleGoldCarry);
   const long long before=held+Min(Max(0LL,oldCap-held),oldRate*(split-begin)/3600);
   robin.castleGoldCarry=before+Min(Max(0LL,cap-before),rate*(now-split)/3600);
   robin.castleIncomeTs=now;
  }
  if(interval!=oldInterval&&oldInterval>0&&robin.heartTimeStamp>0&&robin.heartTimeStamp<=deadline){
   const long long elapsed=deadline-robin.heartTimeStamp;
   // Only natural recovery is capped; completed repairs cannot consume banked rewards.
   if(robin.heart<GetInitHeart())robin.heart=Min((long long)GetInitHeart(),robin.heart+GetHeartAmount()*(elapsed/oldInterval));
   robin.heartTimeStamp=robin.heart>=GetInitHeart()?now:(long)(deadline-(elapsed%oldInterval)*interval/oldInterval);
  }
  for(int h=0;h<TOTALPLAYER;++h)RefreshStat(&ao[h]);SaveGame();
 }
}
bool CastleRepairBusy(){const auto now=MC_knlCurrentTimeStamp();for(auto t:robin.castleRepair.until)if(t>now)return true;return false;}
bool CastleRepairAcknowledgeCompletion(int part,long long receipt){
 if(!CastleRepair::acknowledge(robin.castleRepair,part,receipt))return false;
 UiAttentionInvalidate();SaveGame();NetCheckpoint();return true;
}
bool CastleReceiveInvasion(long long result,bool defended){
 CastleRepairUpdate();const int c=robin.castle;auto& s=robin.castleRepair;
 const auto oldRate=CastleIncomePerHour(),oldCap=CastleIncomeCap();const int oldInterval=CastleEnergyRecoverySeconds();
 const int budget=(int)Min(2000000000LL,CastleIncomeCap()*3/5);
 const bool accepted=CastleRepair::incoming(s,result,defended,MC_knlCurrentTimeStamp(),CastleMenuModel::ActualRoomCount(c),budget,[&](int part){return part==CastleRepair::Turret?CastleMenuModel::TurretLevel(robin.castleProgress,c):CastleMenuModel::ActualRoomLevel(robin.castleProgress,c,part);});
 if(accepted){CastleProductionRebase(oldRate,oldInterval,oldCap);for(int h=0;h<TOTALPLAYER;++h)RefreshStat(&ao[h]);SaveGame();}return accepted;
}
bool CastleStartRepair(int part){
 CastleRepairUpdate();if(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT)return false;
 if(part!=CastleRepair::Turret&&(part<0||part>=CastleMenuModel::ActualRoomCount(robin.castle)))return false;
 const int lv=part==CastleRepair::Turret?CastleMenuModel::TurretLevel(robin.castleProgress,robin.castle):CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,part);
 if(!CastleRepair::start(robin.castleRepair,part,lv,MC_knlCurrentTimeStamp(),robin.gold))return false;SaveGame();NetCheckpoint();return true;
}

long long CastleIncomePerHour(void)
{
	int crew = 0;

	for (int i = 0; i < gTotalCrew; i++) {
		const int idx = GetInvenIdx(ITEM_CREW, i, GRADE_NORMAL);

		if (idx >= 0 && robin.inven[idx].count >= 1)
			crew++;
	}

	const long long base = BalancePacing::incomeHour(robin.castle,crew);

	return base * (100 + CastleBonusOf(CPE_INCOME_PCT)) / 100
        * (100+CastleFacilities::Bonus(robin.castleProgress,robin.castle,false)+CastleEffectiveRoomBonus(robin.castleProgress,robin.castle,CastleRoomGrowth::Income))/100;
}
int CastleEnergyRecoverySeconds(void){
 return HEARTTIME; // Castle growth changes capacity, never regeneration speed.
}
bool CastleProductionReview(){
 if(!getenv("CS_FACILITY_ECONOMY_REVIEW"))return false;
 const auto trace=[](const char* line){const char* path=getenv("CS_CASTLE_REVIEW_PATH");if(path){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';}};
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();const long clock=currentTimeStamp;
 const bool savedAuto=autoPlay;const int savedAutoFrame=autoFrame;
 autoPlay=false;bool ok=true;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=(1u<<CastleMenuModel::VisualCount)-1;
 for(int c=0;c<CastleMenuModel::VisualCount;++c){
  robin.castle=c;robin.castleProgress.owned=(1u<<(c+1))-1;robin.castleRepair={};CastleRepair::normalize(robin.castleRepair,c);
  for(int i=0;i<CastleRoomGrowth::Count(c);++i){
   const long long rate=CastleIncomePerHour();const int interval=CastleEnergyRecoverySeconds(),energyCap=GetInitHeart();
   CastleMenuModel::ActualRoomSlot(robin.castleProgress,i)=5;
   const int effect=CastleRoomGrowth::Room(c,i).effect;
   const bool valid=(CastleEnergyRecoverySeconds()==interval&&(effect!=CastleRoomGrowth::EnergyCapacity||GetInitHeart()>=energyCap))&&(effect==CastleRoomGrowth::Income?CastleIncomePerHour()>rate:CastleIncomePerHour()==rate);
   if(!valid){char line[180];snprintf(line,sizeof(line),"FAIL production actual room castle=%d part=%d effect=%d income=%lld->%lld recovery=%d->%d",c,i,effect,rate,CastleIncomePerHour(),interval,CastleEnergyRecoverySeconds());trace(line);}ok=ok&&valid;
   CastleMenuModel::ActualRoomSlot(robin.castleProgress,i)=0;
  }
 }
 robin.castle=1;robin.castleProgress.owned=3;robin.castleRepair={};CastleRepair::normalize(robin.castleRepair,1);const long now=MC_knlCurrentTimeStamp();currentTimeStamp=now;
 const int interval=CastleEnergyRecoverySeconds();
 robin.heart=0;robin.heartTimeStamp=now-interval*2-7;RefreshHeartTime();
 ok=ok&&robin.heart==Min((long long)GetInitHeart(),2LL*GetHeartAmount())&&robin.heartTimeStamp==now-7;
 if(!ok)trace("FAIL production natural recovery phase");
 robin.heart=GetInitHeart()+7;RefreshHeartTime();ok=ok&&robin.heart==GetInitHeart()+7;
 robin.heart=0;robin.heartTimeStamp=now-interval/2;robin.castleIncomeTs=now-600;robin.castleGoldCarry=0;
 const long long before=CastleIncomeNow(),rate=CastleIncomePerHour(),cap=CastleIncomeCap();robin.gold=0;
 for(int i=0;i<CastleRoomGrowth::Count(1);++i)if(CastleRoomGrowth::Room(1,i).effect==CastleRoomGrowth::Income||CastleRoomGrowth::Room(1,i).effect==CastleRoomGrowth::EnergyCapacity)CastleMenuModel::ActualRoomSlot(robin.castleProgress,i)=5;
 CastleProductionRebase(rate,interval,cap);
 ok=ok&&robin.gold==0&&CastleIncomeNow()==before;
 if(!ok)trace("FAIL production rebase phase");
 const int nextInterval=CastleEnergyRecoverySeconds();
 ok=ok&&robin.heart==0&&now-robin.heartTimeStamp<=nextInterval/2;
 robin.gold=0;robin.castleGoldCarry=0;robin.castleIncomeTs=now-600;robin.castleRepair.materialIncomeTs=now;const long long after=CastleIncomeNow(),take=CastleIncomeTake();
 ok=ok&&robin.gold==take&&take==after&&CastleIncomeTake()==0;
 if(!ok)trace("FAIL production collection phase");
 robin.heart=0;robin.heartTimeStamp=now+1000;RefreshHeartTime();ok=ok&&robin.heart==0&&robin.heartTimeStamp==now;
 robin=*saved;InventoryRestoreOverflow(overflow);currentTimeStamp=clock;autoPlay=savedAuto;autoFrame=savedAutoFrame;
 return ok;
}
void CastleProductionRebase(long long oldGoldPerHour,int oldEnergySeconds,long long oldGoldCap){
 const long now=MC_knlCurrentTimeStamp();
 if(robin.castleIncomeTs>0 && robin.castleIncomeTs<=now){
  const long elapsed=Min((long)INCOME_MAX_SEC,now-robin.castleIncomeTs);
  const long long held=Max(0LL,robin.castleGoldCarry);
  const long long pending=held+Min(Max(0LL,oldGoldCap-held),oldGoldPerHour*elapsed/3600);
  if(oldGoldPerHour!=CastleIncomePerHour() || oldGoldCap!=CastleIncomeCap()){
   // Keep old-rate earnings in the bank. Only explicit collection credits the
   // wallet, so changing rates cannot silently discard earnings at wallet cap.
   robin.castleIncomeTs=now;
   robin.castleGoldCarry=pending;
  }
 }
 else robin.castleIncomeTs=now;
 const long elapsed=robin.heartTimeStamp>0 && robin.heartTimeStamp<=now?now-robin.heartTimeStamp:0;
 // Whole old-rate ticks are credited before translating the remaining fraction.
 if(robin.heart<GetInitHeart() && oldEnergySeconds>0){
  robin.heart=Min((long long)GetInitHeart(),robin.heart+GetHeartAmount()*(long long)(elapsed/oldEnergySeconds));
  const int next=CastleEnergyRecoverySeconds();
  const long partial=elapsed%oldEnergySeconds;
  robin.heartTimeStamp=robin.heart>=GetInitHeart()?now:now-(long)((long long)partial*next/oldEnergySeconds);
 }else robin.heartTimeStamp=now;
}

//금고 상한. 생산 시설이 올린다.
long long CastleIncomeCap(void)
{
	return BalancePacing::incomeCapacity(CastleIncomePerHour(),CastleBonusOf(CPE_INCOME_CAP_PCT)+CastleFacilities::StorageBonus(robin.castleProgress,robin.castle)+CastleEffectiveRoomBonus(robin.castleProgress,robin.castle,CastleRoomGrowth::Storage));
}

//지금 금고에 쌓여 있는 양. 마지막으로 걷은 뒤 흐른 시간으로 센다.
long long CastleIncomeNow(void)
{
	const long now = MC_knlCurrentTimeStamp();

	//처음 들어왔거나 시계가 거꾸로 갔다. 지금을 기준으로 다시 잡는다.
	if (robin.castleIncomeTs <= 0 || robin.castleIncomeTs > now) {
		robin.castleIncomeTs = now;
		return Max(0LL,robin.castleGoldCarry);
	}

	long sec = now - robin.castleIncomeTs;

	if (sec > INCOME_MAX_SEC)
		sec = INCOME_MAX_SEC;

	const long long held=Max(0LL,robin.castleGoldCarry);
	return held+Min(Max(0LL,CastleIncomeCap()-held),CastleIncomePerHour()*sec/3600);
}

//금고를 걷는다. 걷은 양을 돌려준다.
long long CastleIncomeTake(void)
{
 const long long got=CastleIncomeNow(),now=MC_knlCurrentTimeStamp();
 ITEM materials[4];const int count=CastleMaterialIncomeNow(materials,4);
 if(got<=0&&count==0)return 0;
 if(got<0||robin.gold>GOLD_MAX-got)return 0;
 std::unique_ptr<ROBINDATA> before(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 const long long begin=robin.castleRepair.materialIncomeTs>0?robin.castleRepair.materialIncomeTs:robin.castleIncomeTs;
 for(int i=0;i<count;++i)if(!GetItem(materials[i].type,1,materials[i].detail,0,materials[i].count,false)){
  robin=*before;InventoryRestoreOverflow(overflow);return 0;
 }
 if(got>0&&!GetItem(ITEM_GOLD,0,0,0,got,false)){robin=*before;InventoryRestoreOverflow(overflow);return 0;}
 robin.castleIncomeTs=now;robin.castleGoldCarry=0;
 robin.castleRepair.materialIncomeTs=count?now-(now-begin)%MaterialEconomy::ProductionSeconds:(begin>0&&begin<=now?begin:now);
 return got;
}

//---- 지금 쓸 수 있는 가방 칸 ----
//
//Allocated scan range, not a gameplay limit. GetItem grows it when needed.
int GetMaxInven(void)
{
	return InventorySlots();
}

//가방이 가득 차서 못 받은 것이 있는가. 전투 중에는 알림을 띄우지 않고
//표시만 해 두었다가, 로비로 나온 뒤에 한 번 알린다.
bool gInvenFullNotice = false;

//---- 장비인가 ----
//
//무기부터 반지까지(ITEM_SWORD ~ ITEM_RING)가 장비다. 재료나 재화와 달리
//한 점 한 점이 제 옵션과 등급을 가지므로, 같은 종류라도 수량으로 합치면
//안 된다.
bool IsEquipItemType(int type)
{
	//대포도 가방에 싣는 것이라 장비로 센다. 다만 번호가 뒤에 따로 떨어져
	//있어서 범위로는 안 걸린다.
	return (type >= ITEM_SWORD && type <= ITEM_RING) || type == ITEM_CANNON;
}

int GetItem(int type, int lv, int detail, int grade, long long count, int set)
{
    if(nativeSkillObjectReplay)return 0; // Rewards belong to committed gameplay, never presentation replays.
	int i;
	ITEM* it;

	//동료 카드는 lv 0을 "미획득"으로 표시한다(TEXT_NOTACQUIRED).
	//획득한 동료가 lv 0으로 남으면 미획득으로 보이고 튜토리얼 포커싱도 잡히지 않는다.
	if (type == ITEM_CREW && lv < 1)
		lv = 1;

	//占싸븝옙占썰리占쏙옙 占쏙옙占쏙옙占쏙옙占?占쏙옙載ο옙占?占쏙옙占싹댐옙 占싸븝옙
	switch (type) {
	default:
		//case ITEM_WASTE:
		//case ITEM_IRON:
		//case ITEM_LEATHER:
		//case ITEM_CLOTH:
		//case ITEM_WOOD:                                                        
		//case ITEM_ESSENCE:
		//case ITEM_QUEST:
	chk1:

		//---- 장비는 합치지 않는다 ----
		//
		//같은 검을 두 자루 얻으면 "검 x2" 가 아니라 두 자루가 따로 있어야
		//한다. 옵션이 저마다 다르게 굴려지고 등급도 제각각이기 때문이다.
		//같은 칸에 수량만 올리면 나중에 얻은 것의 옵션이 통째로 사라진다.
		//
		//재료와 재화는 지금처럼 수량을 더한다.
		if (IsEquipItemType(type))
			goto chk2;

		//같은종류가 있으면 수량을 더해준다.
		for (i = 0; i < GetMaxInven(); i++) {
			if (robin.inven[i].type == type && robin.inven[i].detail == detail/* && robin.inven[i].grade == grade*/) {
				//수량을 더해준다.
				if (robin.inven[i].count + count < MAXNUM) {
					robin.inven[i].count += count;
					itemObj = i;

					//이미 칸이 있으면 수량만 더하고 지나가므로 lv이 0인 채로 남는다.
					//여기서 올려줘야 미획득 표시가 풀린다.
					if (robin.inven[i].lv < lv)
						robin.inven[i].lv = lv;

				}
				else {

					return 0;
				}
				break;
			}
		}

		if (i < GetMaxInven())
			break;
	case -1:
	chk2:

		//---- 빈 칸 찾기 ----
		//
		//Reuse an empty slot, then allocate another slot without a gameplay cap.
		{
			const int cap = GetMaxInven();

			robin.maxInven = (unsigned short)cap;

			for (i = 0, temp = cap; i < cap; i++) {
				if (robin.inven[i].type == EMPTY) {
					temp = i;
					break;
				}
			}

			if (temp >= cap) { InventoryOverflowAt(cap-TOTALINVENTORY);temp=cap; }
		}

		if (temp < GetMaxInven()) {
			//������ �κ��丮�� �������� �ִ´�.
			itemObj = temp;
			MakeItem(&robin.inven[itemObj], type, lv, grade, detail, set);


			// MakeItem may leave a legacy socket-roll count. Ownership must be
			// the actual grant quantity, including singleton rewards.
			robin.inven[itemObj].count = count;

			robin.inven[itemObj].id = MakeItemId();
			it = GetItemPtr(ITEMPTR_INVEN + itemObj);
			robin.equipGet[itemStartCnt[it->type] + it->detail] = true;

			if(robin.count<65535)++robin.count;

		}
		else {
			//가방 풀

			return 0;
		}
		break;

	case ITEM_GOLD:
		itemObj = EMPTY;
		robin.gold += count;
		if (robin.gold < 0)
			robin.gold = 0;

		//상한을 넘긴 몫은 버린다. 상단 칸이 보여 줄 수 있는 자리수가
		//거기까지다.
		if (robin.gold > GOLD_MAX)
			robin.gold = GOLD_MAX;

		goldFrame = FPS / 2;
		break;
	case ITEM_KEY:
		itemObj = EMPTY;

		break;
	case ITEM_STATUE:
		//�� ȹ���?���� â�� ���� ����
		itemObj = detail;
		robin.statue[detail] = true;
		InitStatue(&ao[raidPlayer]);

		infoFrame = 0;
		npcGetFrame = 0;
		drawHandle = MD_PLAY;
		keyHandle = MK_PLAY;

		break;
	case ITEM_HEART:
		itemObj = EMPTY;
		{
			long long oldHeart = robin.heart;
		robin.heart += count;

			//하트 획득은 보상 화면, 상자, 컬렉션 등 진입점이 여러 개다.
			//각 호출부가 바를 따로 갱신하면 빠지는 경로가 생기므로 실제 재화가
			//늘어나는 이 자리에서 표시 바도 같은 증가량으로 맞춘다.
			//소비 경로는 호출부의 기존 감소 연출을 그대로 사용한다.
			//가챠에서는 카드에서 날아간 currencyMark가 목적 바에 닿는 순간
			//AddBar를 실행한다. 여기서도 다시 갱신하면 하트바가 두 번 차므로
			//실제 수치만 지급하고, 그 외 획득 경로만 이 공통 처리로 표시한다.
			if (count > 0 && drawHandle != MD_GACHA
				&& drawHandle != MD_BOSSRAID) {
				bar[BAR_HEART].count = oldHeart;
				bar[BAR_HEART].add = 0;
				AddBar(&bar[BAR_HEART], robin.heart - oldHeart, BARFRAME);
			}
		}
		//heartFrame = FPS / 2;
		break;
	case ITEM_MEDAL:
		itemObj = EMPTY;
		robin.medal += count;
		medalFrame = FPS;
		break;
	case ITEM_STAR:
		itemObj = EMPTY;
		robin.star += count;
		starFrame = FPS;
		break;
	case ITEM_HAMMER:
		itemObj = EMPTY;
		robin.hammer += count;
		hammerFrame = FPS;
		break;
	case ITEM_SHIELD:
		itemObj = EMPTY;
		robin.shield += count;
		if (robin.shield > GetMaxShield())
			robin.shield = GetMaxShield();
		shieldFrame = FPS;
		break;
	}

	//ITEM_CREW falls through to the default inventory-grant path above; auto-assign to an empty crew slot here.
	//단 튜토리얼에서 동료 편성을 가르치기 전(DEMO_TUTORIAL_CREWMENU)까지는 자동배치하지 않는다.
	//상자에서 얻자마자 편성칸에 들어가 버리면 "동료를 전투에 참가시켜볼까요?" 안내가 할 일이 없다.
	if (type == ITEM_CREW && !(IsTutorialPlaying() && !robin.demoSeen[DEMO_TUTORIAL_CREWMENU])) {
		int crewType = crewData[detail * CREWDATASIZE + CREWDATA_TYPE];
		int emptySlot = -1;
		bool alreadySet = false;

		for (i = 0; i < MAXCREW; i++) {
			if (robin.slotCrew[i] == crewType) {
				alreadySet = true;
				break;
			}
			if (emptySlot == -1 && robin.slotCrew[i] == -1)
				emptySlot = i;
		}

		if (!alreadySet && emptySlot != -1) {
			robin.slotCrew[emptySlot] = crewType;
			crewCnt = GetSlotCrewCnt();
			SetBattleCrew();
		}
	}

	if(type==ITEM_CREW&&count>0){SeasonPass::sync(robin.progression,MC_knlCurrentTimeStamp());robin.progression[SeasonPass::CollectionCards]=(int)std::min(1000000000LL,robin.progression[SeasonPass::CollectionCards]+count);Progression::discover(robin.progression,detail);}
	arenaRewardType = type;
	arenaRewardDetail = detail;
	arenaRewardGrade = grade;
	arenaRewardCnt = count;

	SaveGame();

	return 1;
}

int GetHeroCnt(void)
{
	int i;
	int cnt = 0;
	for (i = 0; i < TOTALCHAR; i++) {
		if (IsGetHero(i) == true) {
			cnt++;
		}
	}

	return cnt;
}

int GetHeroIdx(int type)
{
	int i;
	int cnt = GetHeroCnt();
	int idx = 0;
	for (i = 0; i < TOTALCHAR; i++) {
		if (IsGetHero(i) == true) {
			if (i == type)
				return idx;
			idx++;
		}
	}

	return cnt;
}

//히어로를 가지고 있는가.
//
//게임을 시작할 때 자리에 서는 히어로를 고르는 값이다. 여기를 항상 참으로
//바꿨더니 시작하자마자 셋이 다 서 버렸다. 그러면 안 된다.
//
//동료 스킬로 부르는 소환은 이 검사를 타지 않는다. 그쪽은 ao[SOLDIER] 칸에
//따로 세우므로(Func_Movement 의 SUMMONHERO) 여기와 상관이 없다.
void HeroFragmentsEnsure(){
 robin.heroFragments[ROBIN]=Max(100,robin.heroFragments[ROBIN]);
 if(robin.heroFragmentVersion==1)return;
 for(int h=0;h<3;++h){
  robin.heroFragments[h]=Max(0,robin.heroFragments[h]);
  if(h==ROBIN||robin.lv>=getHeroLv[h])robin.heroFragments[h]=Max(100,robin.heroFragments[h]);
 }
 robin.heroFragmentVersion=1;
}
int HeroFragmentRequired(int hero){return hero>=0&&hero<3?HeroFragmentPacing::Required:0;}
int HeroFragmentCount(int hero){HeroFragmentsEnsure();return hero>=0&&hero<3?robin.heroFragments[hero]:0;}
int HeroFragmentRewardTarget(){
 HeroFragmentsEnsure();const int locked=HeroFragmentPacing::target(robin.heroFragments[DIANA],robin.heroFragments[MAXX]);
 if(locked>=0)return locked;
 int levels[3];for(int h=0;h<3;++h)levels[h]=HeroGrowthLevel(h);
 return HeroFragmentGrowth::target(levels,robin.heroFragments,robin.progression[Progression::HeroTrainingTarget]);
}
bool SetHeroFragmentTrainingTarget(int hero){
 if(hero<0||hero>=3||!IsGetHero(hero)||IsStageRealtime()||MergeRouletteActive()||StageRunPersistentEquipment(0)||
  (NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT))return false;
 robin.progression[Progression::HeroTrainingTarget]=hero;UiAttentionInvalidate();SaveGame();NetCheckpoint();return true;
}
int HeroGrowthLevel(int hero){return hero>=0&&hero<3?HeroLevel::advance(1,robin.charData[hero].exps,NextExp):0;}
bool QuoteHeroGrowthStats(int hero,HeroGrowthStatsQuote* quote){
 if(!quote||hero<0||hero>=3||!IsGetHero(hero))return false;
 static OBJECT saved;saved=ao[PLAYER];const int armor=extraArmor;
 ao[PLAYER].type=ao[PLAYER].cmf=hero;InitStat(&ao[PLAYER]);
 memcpy(ao[PLAYER].equip,robin.charData[hero].equip,sizeof(ao[PLAYER].equip));
 memcpy(ao[PLAYER].skillLv,robin.charData[hero].skillLv,sizeof(ao[PLAYER].skillLv));
 memcpy(ao[PLAYER].getSkillList,robin.charData[hero].getSkillList,sizeof(ao[PLAYER].getSkillList));
 ao[PLAYER].lv=HeroGrowthLevel(hero);ao[PLAYER].exps=robin.charData[hero].exps;RefreshStat(&ao[PLAYER]);
 quote->attack=ao[PLAYER].ps[PS_DMG];quote->health=ao[PLAYER].ps[PS_HP];
 ao[PLAYER].lv=std::min(HeroFragmentGrowth::MaxLevel,ao[PLAYER].lv+1);RefreshStat(&ao[PLAYER]);
 quote->nextAttack=ao[PLAYER].ps[PS_DMG];quote->nextHealth=ao[PLAYER].ps[PS_HP];
 ao[PLAYER]=saved;extraArmor=armor;return true;
}
int HeroGrowthAvailableFragments(int hero){return hero>=0&&hero<3?HeroFragmentGrowth::available(HeroFragmentCount(hero)):0;}
bool CanUpgradeHero(int hero){
 if(hero<0||hero>=3||!IsGetHero(hero)||IsStageRealtime()||MergeRouletteActive()||StageRunPersistentEquipment(0)||
  (NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT))return false;
 const int lv=HeroGrowthLevel(hero),cost=HeroFragmentGrowth::fragments(lv);
 return cost>0&&HeroGrowthAvailableFragments(hero)>=cost&&robin.gold>=HeroFragmentGrowth::gold(lv);
}
bool UpgradeHeroFragments(int hero){
 if(!CanUpgradeHero(hero))return false;const int lv=HeroGrowthLevel(hero);
 if(!HeroFragmentGrowth::upgrade(lv,robin.heroFragments[hero],robin.gold))return false;
 // Retain the existing hero-save field and curve as a level encoding, not earned EXP.
 robin.charData[hero].exps=(int)NextExp(lv);
 for(int i=0;i<TOTALPLAYER;++i)if(ao[i].lv>0&&ao[i].type==hero&&(i==PLAYER||i==hero)){
  ao[i].exps=robin.charData[hero].exps;ao[i].lv=lv+1;RefreshStat(&ao[i]);
 }
 char growth[80];snprintf(growth,sizeof(growth),"Lv.%d -> Lv.%d",lv,lv+1);
 AccountUpgradeAward(AccountUpgrade::Hero,1,lv+1,u8"히어로 성장 완료",growth);
 UiAttentionInvalidate();SaveGame();NetCheckpoint();PlayMusic(M_LEVELUP);return true;
}
int HeroFragmentDailyAmount(int hero){return hero<0?0:IsGetHero(hero)?HERO_GROWTH_DAILY_FRAGMENTS:HeroFragmentPacing::dailyChest(hero);}
int HeroFragmentRegionAmount(int hero){return hero<0?0:IsGetHero(hero)?HERO_GROWTH_REGION_FRAGMENTS:HeroFragmentPacing::regionClear(hero);}
bool IsGetHero(int type){
 HeroFragmentsEnsure();
 return type>=0&&type<3&&(type==ROBIN||HeroFragmentCount(type)>=HeroFragmentRequired(type));
}
bool GrantHeroFragments(int hero,int count,bool persist){
 if(hero<ROBIN||hero>=3||count<=0)return false;
 HeroFragmentsEnsure();
 if(count>1000000000-robin.heroFragments[hero])return false;
 const bool wasUnlocked=IsGetHero(hero);robin.heroFragments[hero]+=count;UiAttentionInvalidate();
 if(!wasUnlocked&&IsGetHero(hero))Funnel::Mark(hero==DIANA?Funnel::GunnerUnlock:Funnel::HunterUnlock);
 if(persist)SaveGame();
 return true;
}
int GrantRegionClearHeroFragments(int* captainFragments){
 if(captainFragments)*captainFragments=0;
 EarlyProgressionEnsure();
 const int day=Progression::day(MC_knlCurrentTimeStamp());
 const int receipt=robin.earlyProgression.regionClears;
 if(!HeroRegionFragmentLedger::canClaim(receipt,day))return -1;
 const int hero=HeroFragmentRewardTarget();
 if(hero<0||!GrantHeroFragments(hero,HeroFragmentRegionAmount(hero),false))return -1;
 if(hero!=ROBIN&&HeroGrowthLevel(ROBIN)<HeroFragmentGrowth::MaxLevel&&GrantHeroFragments(ROBIN,HERO_GROWTH_CAPTAIN_REGION_FRAGMENTS,false))
  if(captainFragments)*captainFragments=HERO_GROWTH_CAPTAIN_REGION_FRAGMENTS;
 robin.earlyProgression.regionClears=HeroRegionFragmentLedger::afterClaim(receipt,day);
 return hero;
}

int GetItemName(int type, int detail, int grade)
{
	int tName = detail;

	switch (type) {
	default:
		//if (type < ITEM_NECK)
		//	tName = itemNameOrder[detail * TOTALGRADE + grade];
		break;
	case ITEM_RECIPE:
	case ITEM_GOLD:
		tName = 0;
		break;
	case ITEM_CREW:
		return TEXT_MONSTERNAME_START + crewData[detail * CREWDATASIZE + CREWDATA_TYPE];
	case ITEM_SKILL:
		return TEXT_SKILLNAME_COMMON_ROBIN1 + detail;
	case ITEM_KEY:
		if (detail == ITEM_KEY14)
			tName += ROBIN;
		break;
	}

	return tName + itemNameStart[type];
}

int GetItemIcon(int type, int detail, int grade)
{
	if(type>=ITEM_GUNTLET&&type<=ITEM_GLOVE)return NativeGearIcons::Glove(type-ITEM_GUNTLET,detail);
	if (type == ITEM_RECIPE)
		return 24;

	//if (type == ITEM_GOLD)
	if (type == ITEM_GOLD)
		return ICON_GOLD;

	if (type == ITEM_HEART)
		return ICON_HEART;

	if (type == ITEM_MEDAL)
		return ICON_MEDAL;

	if (type == ITEM_STAR)
		return ICON_STAR;

	if (type == ITEM_HAMMER)
		return ICON_HAMMER;

	if (type == ITEM_BOX)
		return ICON_BOX + detail;

	if (type == ITEM_KEY && detail == ITEM_KEY14)
		detail += ROBIN;

	return itemIconTable[itemStartCnt[type] + detail];
}


long long GetUpgradeHammer(int type, int detail, int grade, int lv)
{
	if(lv<0||lv>=itemUpgradeHammer_COUNT||detail<0||grade<0||grade>=TOTALGRADE)return -1;
	return itemUpgradeHammer[lv] * (detail * TOTALGRADE + grade + 1);
}

long long EquipmentEnhanceCost(const ITEM* it){
 if(!it||!IsEquipItemType(it->type)||it->type>=ITEM_NECK||it->cooldown<0||it->cooldown>=itemUpgradeHammer_COUNT)return -1;
 return GetUpgradeHammer(it->type,it->detail,it->grade,it->cooldown);
}
int EquipmentSalvageHammers(const ITEM* it){
 if(!it||it->type<ITEM_SWORD||it->type>=ITEM_NECK||!IsEquipItemType(it->type)||it->count<=0)return 0;
 return Max(1,Min(6,GetItemStar(it->type,it->detail,it->grade)));
}
unsigned long long EquipmentSalvageFingerprint(const ITEM* it){
 if(!it)return 0;unsigned long long value=1469598103934665603ULL;const auto hash=[&](long long x){value^=(unsigned long long)x;value*=1099511628211ULL;};
 hash(it->id);hash(it->type);hash(it->detail);hash(it->grade);hash(it->lv);hash(it->count);hash(it->cooldown);hash(it->locked);
 for(const auto& option:it->option){hash(option[0]);hash(option[1]);}for(auto socket:it->socket)hash(socket);return value;
}
bool CanSalvageEquipment(int index){
 if(index<0||index>=GetMaxInven())return false;const auto& it=robin.inven[index];
 if(!it.id||it.locked||EquipmentSalvageHammers(&it)<=0)return false;
 for(int h=0;h<TOTALCHAR;++h)for(int s=0;s<TOTALEQUIP;++s)if(robin.charData[h].equip[s].type!=EMPTY&&robin.charData[h].equip[s].id==it.id)return false;
 for(int h=0;h<TOTALCHAR;++h)for(int s=0;s<TOTALEQUIP;++s)if(ao[h].equip[s].type!=EMPTY&&ao[h].equip[s].id==it.id)return false;
 if(it.type<=ITEM_BOOMERANG&&it.count==1){bool another=false;for(int n=0;n<GetMaxInven();++n)if(n!=index&&robin.inven[n].type==it.type&&robin.inven[n].count>0){another=true;break;}if(!another)return false;}
 return true;
}
bool SalvageEquipmentInventory(int index,unsigned long long fingerprint){
 if(!CanSalvageEquipment(index)||(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT))return false;
 auto& it=robin.inven[index];if(EquipmentSalvageFingerprint(&it)!=fingerprint)return false;
 const int reward=EquipmentSalvageHammers(&it);if(robin.hammer>std::numeric_limits<long long>::max()-reward)return false;
 if(--it.count<=0){memset(&it,0,sizeof(it));it.type=EMPTY;if(robin.count>0)--robin.count;}
 robin.hammer+=reward;UiAttentionInvalidate();SaveGame();NetCheckpoint();return true;
}
bool EnhanceEquipmentInventory(int index){
 if(index<0||index>=GetMaxInven()||(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT))return false;
 ITEM& it=robin.inven[index];const long long cost=EquipmentEnhanceCost(&it);
 if(!EquipmentEnhanceReady(&it))return false;
 const auto gold=EquipmentEnhanceGold(&it);UpgradeMaterial materials[2]={EquipmentEnhanceMaterial(&it,0),EquipmentEnhanceMaterial(&it,1)};
 robin.hammer-=cost;robin.gold-=gold;for(const auto& need:materials)ConsumeMergeMaterial(need.type,need.detail,need.count);++it.cooldown;
 // Update only this physical item, never another copy with the same artwork.
 if(it.id)for(int h=0;h<TOTALCHAR;++h)for(int s=0;s<TOTALEQUIP;++s)
  if(robin.charData[h].equip[s].id==it.id)robin.charData[h].equip[s].cooldown=it.cooldown;
 if(it.id)for(int h=0;h<PLAYERALL;++h){bool changed=false;for(int s=0;s<TOTALEQUIP;++s)
  if(ao[h].equip[s].id==it.id){ao[h].equip[s].cooldown=it.cooldown;changed=true;}if(changed)RefreshStat(&ao[h]);}
 char growth[80];snprintf(growth,sizeof(growth),u8"장비 강화 +%d",it.cooldown);
 AccountUpgradeAward(AccountUpgrade::Equipment,GetItemStar(it.type,it.detail,it.grade),it.cooldown,u8"장비 강화 완료",growth);
 SaveGame();NetCheckpoint();return true;
}

int GetStageBossObjectIdx(void)
{
	int i;
	int bossType = GetStageBossType();//보스타입이 중복이 되지 않는다는 전제하
	for (i = ENEMY; i < NEUTRAL; i++) {
		if (ao[i].active == true && ao[i].type == bossType && ao[i].mom == i) {
			return i;
		}
	}

	return false;
}

int GetStageBossIdx(void)
{
	int i;

	//이 방의 첫 칸이 wave[] 에서 몇 번째 원소인가.
	//
	//아래 루프가 읽는 자리를 WAVEDATASIZE 로 묶어내면 그대로 이 식이다.
	//전에는 읽는 식과 돌려주는 식을 따로 적었고, 돌려주는 쪽에
	//MAXWAVEENEMY 가 빠져 있었다(stage*100+room 대 stage*300+room*3).
	//그래서 방금 "보스가 맞다"고 확인한 칸이 아니라 엉뚱한 칸의 번호를
	//주었고, 두 식이 우연히 같아지는 stage 0 / room 0 에서만 맞았다.
	//
	//확인하는 자리와 값을 내는 자리가 같아야 한다. 한 번만 적어둔다.
	const int roomHead = robin.stage * MAXWAVE * MAXWAVEENEMY
		+ robin.room * MAXWAVEENEMY;

	for (i = 0; i < MAXWAVEENEMY; i++) {
		//소보스/중보스/대보스가 전부 보스 자리다. == 로 비교하면 소보스만 걸린다.
		if (wave[(roomHead + i) * WAVEDATASIZE + 2] >= MONSTERTYPE_BOSS)
			return roomHead + i;
	}

	//이 방에 보스가 없다. 예전 코드도 루프를 빠져나온 i(=MAXWAVEENEMY)를
	//그대로 썼으므로 다음 방의 첫 칸을 가리킨다. 그 뜻은 건드리지 않는다.
	//
	//다만 맨 끝 방(stage 99 / room 99)에서는 그 "다음 방"이 없다.
	//wave_COUNT 가 90000 이라 마지막 원소가 29999 인데 30000 이 나온다.
	//부르는 쪽이 곧바로 wave[] 를 읽으므로 여기서 막아둔다.
	const int lastIdx = wave_COUNT / WAVEDATASIZE - 1;

	return Min(roomHead + i, lastIdx);
}

int GetStageBossType()
{
	return wave[GetStageBossIdx() * WAVEDATASIZE + 0];
}

//이 스테이지의 보스. 화면에 얼굴과 이름으로 나오는 그 보스다.
//
//GetStageBossType() 과 다르다. 그쪽은 "지금 방"의 wave 에서 보스를 찾으므로,
//로비나 0번 방에서 부르면 그 방의 잡몹(달팽이)이 나온다. 스테이지 0 의 보스는
//개구리인데 입장창에 달팽이가 떴던 것이 그래서다.
//
//보스 배지(DayBarDraw)와 멸망전 입장창이 같은 값을 보게 하려고 한 곳에 둔다.
//따로 적으면 한쪽만 고치고 다른 쪽을 잊는다.
int GetStageBossFace(void)
{
	//boss[] 는 18 개뿐인데 스테이지는 그보다 많이 갈 수 있다.
	const int idx = Max(0, Min(robin.stage, boss_COUNT - 1));

	return boss[idx];
}

int GetItemPrice(ITEM* it)
{
	int i, j, rt;
	int mod = 100;

	if (it->type < ITEM_WASTE) {
		//등급별 가격조정
		switch (it->grade) {
		default:
			mod = 100;
			break;
		case GRADE_SUPERIOR:
			//mod = 110;
			mod = 120;
			break;
		case GRADE_RARE:
			mod = 140;
			break;
#ifdef SETITEM
		case GRADE_SET:
			//mod = 150;
			mod = 190;
			break;
#endif
		case GRADE_EPIC:
			//mod = 180;
			mod = 250;
			break;
		case GRADE_LEGEND:
			//mod = 250;
			mod = 390;
			break;
		}

		//소켓별 가격조정
		mod += it->count * 5;

		//강화단계
		mod += it->cooldown * 10;

		for (i = 0; i < 6; i++) {
			if (it->option[i][0] != EMPTYINT) {
				const int* orPtr;

				j = Min(SUFFIX_RESERVED3, it->option[i][0]);
				orPtr = &optionRange[it->option[i][0] * 6];

				if (it->option[i][1] > *(orPtr + 4) + *(orPtr + 5))
					mod += optionValue[j] * 12;
				else if (it->option[i][1] > *(orPtr + 2) + *(orPtr + 3))
					mod += optionValue[j] * 9;
				else if (it->option[i][1] > *orPtr + *(orPtr + 1))
					mod += optionValue[j] * 6;
				else
					mod += optionValue[j] * 3;
			}
		}
	}

	if (it->type == ITEM_RECIPE) {
		mod += it->grade * 20;
		rt = itemPrice[itemStartCnt[it->detail >> 3] + (it->detail & 0x07)] / RECIPEGOLDRATIO;
	}
	else
		rt = itemPrice[itemStartCnt[it->type] + it->detail];

	rt = rt * mod / 100;

	if (it->type == ITEM_GEM || it->type == ITEM_RING || it->type == ITEM_NECK)
		rt = 100 + arenaFloor / 10 * 10 + Max(100, Random(100 * (arenaFloor / 10) * ((arenaFloor / 10) - 1)));

	//if (rt < 10)
	//	rt = 10;
	//else if (rt > 65535)
	//	rt = 65535;

	return rt;
}

int GetCharPrice(int obj)
{
	int i, value;

	value = 0;
	for (i = 0; i < TOTALEQUIP; i++) {
		if (ao[obj].equip[i].type != EMPTY)
			value += GetItemPow(ao[obj].equip[i].type, ao[obj].equip[i].detail, ao[obj].equip[i].cooldown);
	}

	//value /= GOLDRATIO * 100;

	return value;
}

int GetItemPow(int type, int detail, int cooldown)
{
	int value;
	//아래 switch가 못 잡는 타입이 오면 그대로 배율로 쓰인다. 100이 등가다.
	unsigned char ratio = 100;

	switch (type) {
	case ITEM_SWORD://0
	case ITEM_GUN://1
	case ITEM_BOOMERANG://2
	case ITEM_HELM://3
	case ITEM_HAT://4
	case ITEM_CAP://5
	case ITEM_ARMOR://6
	case ITEM_VEST://7
	case ITEM_COAT://8
	case ITEM_GUNTLET://9
	case ITEM_ARMLET://10
	case ITEM_GLOVE://11
	case ITEM_KILT://12
	case ITEM_SKIRT://13
	case ITEM_PANTS://14
	case ITEM_GREAVES://15
	case ITEM_SHOES://16
	case ITEM_BOOTS://17
		ratio = itemRatio[type / 3];
		break;
	case ITEM_NECK://18
		ratio = itemRatio[EQUIP_NECK];
		break;
	case ITEM_RING://19
		ratio = itemRatio[EQUIP_RING];
		break;
	}
	//----------------------------------------------------------------------
	// 이 무기가 몇 번째 자루인가. itemPow 에서 그 자리를 찾는다.
	//
	// 예전에는 itemLevelLimit[2 * detail + 1] 을 그대로 썼다. 그 표는 16 칸
	// (여덟 자루분)뿐인데 검은 detail 이 35 개다. 여덟 자루째부터 남의
	// 메모리를 읽어 공격력이 아무 값이나 됐다.
	//
	// 표 안이면 표를 따르고, 밖이면 그 표가 그리던 규칙을 잇는다 - 자루
	// 하나에 다섯 칸씩이다(0, 5, 10, ... 35). itemPow 는 220 칸이라 마흔네
	// 자루까지 닿는다.
	//----------------------------------------------------------------------
	{
		int base;
		long long raw;

		if (2 * detail + 1 < itemLevelLimit_COUNT)
			base = itemLevelLimit[2 * detail + 1];
		else
			base = detail * ITEMPOW_PER_TIER;

		if (base < 0)
			base = 0;

		if (base >= itemPow_COUNT)
			base = itemPow_COUNT - 1;

		//------------------------------------------------------------------
		// 강화는 표를 한 칸씩 밀지 않는다. 배율을 곱한다.
		//
		// 예전에는 itemPow[base + cooldown] 이었다. 그 표가 +1 씩 오르는
		// 등차라, 다섯 레벨을 올려도 +4 였다. 그런데 자루 사이는 +5 다.
		// 강화보다 새 자루를 줍는 편이 언제나 나아서 강화할 이유가 없었다.
		//
		// 방어구와 같은 표를 본다(EquipLevelMul). 같은 "레벨 5" 가 부위마다
		// 다른 뜻이면 밸런스를 잡을 수 없다.
		//------------------------------------------------------------------
		raw = (long long)itemPow[base] * ratio / 100;

		if (cooldown > 0) {
			long long scaled = RoundDiv(raw *
				EquipLevelMul(GetItemStar(type, detail, GRADE_NORMAL), cooldown), 100);

			raw = Max(raw + cooldown, scaled);
		}

		value = (int)raw;
	}

	return value;
}

//동료를 한 레벨 더 올릴 수 있는 최대 레벨.
//비용표 upgradeCostCrew의 한 줄이 (조각, 골드) 쌍 CREWUPGRADECOSTCNT개라, 표 밖을
//읽지 않으려면 여기까지만 올릴 수 있다. 표를 늘리면 이 값도 같이 늘어난다.
int GetCrewMaxLevel(void)
{
	return (int)(sizeof(upgradeCostCrew[0]) / sizeof(upgradeCostCrew[0][0])) / 2;
}
int GetCrewMaxLevelFor(const ITEM* it){
 if(!it||it->type!=ITEM_CREW)return 0;
 const int star=GetItemStar(ITEM_CREW,it->detail,it->grade);
 if(star<1||star>upgradeCostCrew_ROWS)return 0;
 for(int lv=1;lv<GetCrewMaxLevel();++lv)
  if(upgradeCostCrew[star-1][lv*2]==0&&upgradeCostCrew[star-1][lv*2+1]==0)return lv;
 return GetCrewMaxLevel();
}

//이번 레벨업에 드는 값. what이 0이면 동료 조각 수, 1이면 골드다.
//올릴 수 없는 상태면 0을 준다.
long long GetCrewUpgradeCost(ITEM* it, int what)
{
	int star;

	if (it == NULL || it->type != ITEM_CREW)
		return 0;

	//레벨 0은 아직 안 뽑은 동료라 올릴 대상이 아니다.
	if (it->lv <= 0 || it->lv >= GetCrewMaxLevelFor(it))
		return 0;

	star = GetItemStar(ITEM_CREW, it->detail, it->grade);

	//표는 1성부터 6성까지다. 데이터가 어긋나면 표 밖을 읽는다.
	//포인터가 되어 sizeof(upgradeCostCrew) 는 배열 크기가 아니라 포인터 크기다.
	if (star < 1 || star > upgradeCostCrew_ROWS)
		return 0;

	return upgradeCostCrew[star - 1][it->lv * 2 + (what ? 1 : 0)];
}

//조각과 골드가 둘 다 모였는지.
bool CanCrewLevelUp(ITEM* it)
{
	long long needPiece = GetCrewUpgradeCost(it, 0);
	long long needGold = GetCrewUpgradeCost(it, 1);

	//올릴 수 없는 상태(최대 레벨/미보유)면 비용이 0으로 온다.
	if (needPiece == 0 && needGold == 0)
		return false;

	return (long long)it->count >= needPiece && robin.gold >= needGold;
}

//동료 강화 배율. 별마다 줄이 다르다. Config/BalanceConfig.h 에 있다.
//
//별이 높으면 올릴 레벨이 적은 대신 한 레벨이 크고, 만렙 배율도 조금
//높다(10 배 ~ 15 배). 클래시로얄이 등급마다 만렙 번호가 다른 것과 같다.
//표는 만렙 뒤를 만렙 값으로 채워 두었으므로, 레벨이 넘쳐도 0 이 되지
//않고 만렙 값에서 멈춘다.
int CrewLevelMul(int star, int lv)
{
	static const unsigned short mul[CREW_LEVEL_MUL_ROWS][CREW_LEVEL_MUL_COLS] =
		{ CREW_LEVEL_MUL_LIST };

	//별은 1 부터다. 데이터가 어긋나도 표 밖을 읽지 않는다.
	star--;

	if (star < 0)
		star = 0;

	if (star >= CREW_LEVEL_MUL_ROWS)
		star = CREW_LEVEL_MUL_ROWS - 1;

	//동료 레벨은 1 부터다. 1 이 강화 안 한 것이라 첨자를 하나 뺀다.
	lv--;

	if (lv < 0)
		lv = 0;

	if (lv >= CREW_LEVEL_MUL_COLS)
		lv = CREW_LEVEL_MUL_COLS - 1;

	return mul[star][lv];
}

//==========================================================================
// 스킬 표를 뜻으로 읽는다
//
// skillData 는 폭이 29 인데, 같은 칸이 kind 마다 다른 것을 뜻한다.
// target 하나만 해도 네 가지다.
//
//     ACTIVE      연타수 상한
//     CREWBULLET  총알 그림 번호
//     HEROSKILL   어느 히어로가 쓰는가 (오브젝트 칸)
//     SUMMONHERO  어디에 세우는가 (오브젝트 칸)
//
// 그래서 skillData[i * SKILLDATASIZE + SKILLDATA_TARGET] 라고 적힌 곳을
// 봐도 그게 무엇인지 알 수 없다. kind 를 같이 봐야 안다. 실제로 그 탓에
// 두 곳이 SUMMON 의 몬스터를 엉뚱한 칸에서 읽고 있었다.
//
// 뜻마다 함수를 하나씩 둔다. 읽는 쪽은 kind 를 몰라도 되고, 나중에 표를
// kind 별로 쪼갤 때 고칠 곳은 이 함수들 안뿐이다.
//==========================================================================

//이 스킬이 어떤 종류인가. ACTIVE PASSIVE CREWBULLET ...
int SkillKind(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_KIND];
}

//한 번 발동에 몇 대까지 때리는가. ACTIVE 만 뜻이 있다.
//IsHitPossible() 이 이것으로 연타를 끊는다.
int SkillHitMax(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_HITMAX];
}

//날아가는 총알의 그림 번호. CREWBULLET 만 뜻이 있다.
int SkillBulletIcon(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_BULLETICON];
}

//이 스킬이 어느 오브젝트 칸에서 벌어지는가.
//HEROSKILL 이면 그 히어로 자신(ROBIN), SUMMONHERO 면 소환칸(SOLDIER) 이다.
int SkillHostObj(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_HOSTOBJ];
}

//불러내는 몬스터. SUMMON 과 CREWSUMMON 이 쓴다.
//
//target 이 아니라 obj_info 다. 표를 보면 SUMMON 줄은
//    SUMMON, SOLDIER, NPC_SHIP, ...
//이고 몬스터는 셋째 칸이다. 둘째 칸은 어디에 세울지를 말한다.
int SkillSummonEnemy(int skillIdx)
{
	int sub;

	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return -1;

	sub = skillData[skillIdx * SKILLDATASIZE + SKILLDATA_SUMMONENEMY];

	if (sub < 0 || sub >= gTotalEnemy)
		return -1;

	return sub;
}

//이 스킬이 대신 발동시키는 히어로 스킬.
//
//HEROSKILL 은 obj_info 에, SUMMONHERO 는 obj_detail 에 들어 있다. 칸이
//다른 것에 뜻은 없다 - 그냥 그렇게 적혀 있다.
int SkillHeroSkill(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return -1;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_HEROSKILL];
}

//소환체가 설 x 좌표. SUMMONHERO 만 뜻이 있다.
int SkillSummonX(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_SUMMONX];
}

//이 스킬이 어떤 공격으로 나가는가. ROBIN_SKILL_AIRCRASH 같은 값이다.
int SkillAttackType(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_ATTACKTYPE];
}

//소환 히어로에게 입힐 장비. SUMMONHERO 가 여섯 부위를 들고 있다.
int SkillSummonEquip(int skillIdx, int slot)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	if (slot < 0 || slot >= SKILL_SUMMON_EQUIP_CNT)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_EQUIP1 + slot];
}

//이 스킬의 효능 수치.
//
//히어로 스킬이 버프 % 나 흡혈 % 같은 것을 여기 들고 있다. 동료 쪽은
//이제 안 쓴다 - 동료의 세기는 crewData 의 str 이다.
int SkillValue(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_VALUE];
}

//불러낼 히어로가 누구인가. SUMMONHERO 만 뜻이 있다(MAXX 등).
//
//같은 obj_info 칸인데 SUMMON 은 몬스터를, SUMMONHERO 는 히어로를 넣는다.
//둘을 한 함수로 묶으면 몬스터 번호와 히어로 번호가 섞이므로 나눠 둔다.
int SkillSummonHeroType(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return -1;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_HEROTYPE];
}

//총알로 날아갈 오브젝트 종류. CREWBULLET 이 쓴다(ADDOBJ_SLING 등).
//그림은 SkillBulletIcon 이 따로 들고 있다.
int SkillBulletObj(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_BULLETOBJ];
}

//이 스킬 한 대가 기본공격의 몇 % 인가. 100 이 기본공격 그대로다.
//
//값이 없으면(0) 100 으로 본다. 안 적어 둔 줄이 0 배가 되면 안 된다.
int SkillDamagePct(int skillIdx)
{
	int v;

	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 100;

	v = skillData[skillIdx * SKILLDATASIZE + SKILLDATA_DMGPCT];

	return (v > 0) ? v : 100;
}

//이 스킬의 재사용 대기. 히어로 스킬만 뜻이 있다(FPS * 10 같은 값).
int SkillCooldown(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_COOLDOWN];
}

//스킬 카드의 별.
int SkillStar(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 1;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_STAR];
}

//스킬 아이콘.
//
//칸이 둘이다. 히어로 줄은 reserved2 를 쓰고 동료 줄은 icon 을 쓴다.
//어느 쪽이 채워져 있는지로 고른다 - 히어로 90 행 중 88 행이 reserved2 를
//들고 있고, 동료 213 행 중 185 행은 둘 다 비어 있다(총알 그림을 쓴다).
//나중에 한 칸으로 합칠 자리다.
int SkillIcon(int skillIdx)
{
	if (skillIdx < 0 || skillIdx >= gTotalSkill)
		return 0;

	return skillData[skillIdx * SKILLDATASIZE + SKILLDATA_ICON];
}

//동료의 공격력.
//
//그 동료의 기본 수치(첫 스킬의 LV1 값)에 강화 배율을 곱한다. 그것이 전부다.
//
//[여기 있던 것을 왜 걷어냈나]
//
//전에는 두 가지를 식으로 하고 있었다.
//
//  1. 레벨마다 모든 동료의 최소/최대를 다시 재서 [10, S] 구간으로 폈다.
//  2. S 는 로빈의 가장 강한 검 기본값의 절반이었다.
//
//1 번 탓에 동료 레벨업이 공격력을 거의 안 올렸다. 레벨이 올라도 그 레벨의
//최소/최대로 다시 펴니, 동료들 사이의 순위가 같으면 lv1 이나 lv15 나 같은
//값이 나왔다. 카드와 골드를 태워도 세지지 않았다.
//
//2 번은 "동료가 로빈보다 세면 안 된다" 는 규칙을 식에 박은 것이다. 규칙을
//식에 박으면 데이터를 아무리 고쳐도 식이 도로 눌러버린다. 강약은 데이터가
//말해야 한다 - 낮은 장비를 낀 로빈이 좋은 동료를 얻었으면 동료가 더 센 것이
//맞다.
//
//동료 사이의 강약도 데이터에 있다. skillData 의 LV1 값이 그 순서다.
long long GetCrewPower(int detail, int lv)
{
	long long base;

	if (detail < 0 || detail >= gTotalCrew)
		return 0;


	base = crewData[detail * CREWDATASIZE + CREWDATA_STR];

	if (base <= 0)
		return 0;

	//작은 값이 제자리걸음 하지 않게. 장비(GetEquipValue)와 같은 규칙이다.
	return Max(base + (lv - 1),
		RoundDiv(base * CrewLevelMul(
			GetItemStar(ITEM_CREW, detail, GRADE_NORMAL), lv), 100))*(100+CastleEffectiveCrewBonus(robin.castleProgress,robin.castle,MergeTrees::Role(detail)))/100;
}

//==========================================================================
// 장비 강화
//
// 동료 쪽(GetCrewUpgradeCost 등)과 같은 얼개다. 비용표도 모양이 같다.
//     upgradeCostEquip[별 - 1][레벨 * 2 + (0:조각, 1:골드)]
//==========================================================================

int GetEquipMaxLevel(void)
{
	//표의 한 줄이 레벨마다 두 칸(조각, 골드)을 쓴다.
	return upgradeCostEquip_COLS / 2;
}

//강화 배율. 표는 Config/BalanceConfig.h 에 있다.
int EquipLevelMul(int star, int lv)
{
	static const unsigned short mul[EQUIP_LEVEL_MUL_ROWS][EQUIP_LEVEL_MUL_COLS] =
		{ EQUIP_LEVEL_MUL_LIST };

	star--;

	if (star < 0)
		star = 0;

	if (star >= EQUIP_LEVEL_MUL_ROWS)
		star = EQUIP_LEVEL_MUL_ROWS - 1;

	//장비 강화 레벨은 0 이 강화 안 한 것이라 그대로 쓴다.
	if (lv < 0)
		lv = 0;

	if (lv >= EQUIP_LEVEL_MUL_COLS)
		lv = EQUIP_LEVEL_MUL_COLS - 1;

	return mul[star][lv];
}

//강화까지 반영한 장비 한 점의 값.
//
//곱하기만 하면 작은 값이 제자리걸음을 한다. 값이 5 인 장비를 한 레벨
//올리면 5 * 104 / 100 = 5 다. 올렸는데 그대로면 고장으로 보인다.
//그래서 적어도 레벨 수만큼은 오르게 한다.
long long GetEquipValue(ITEM* it)
{
	long long base, scaled;

	if (it == NULL || it->type == EMPTY)
		return 0;

	base = it->value;

	if (it->cooldown <= 0)
		return base;

	scaled = RoundDiv(base * EquipLevelMul(
		GetItemStar(it->type, it->detail, it->grade), it->cooldown), 100);

	return Max(base + it->cooldown, scaled);
}

//이 장비를 그 레벨에서 썼을 때의 공격력.
//
//사본에 레벨을 갈아끼워 물어보고 되돌린다. 원본은 안 바뀐다.
//
//[강화 레벨은 lv 이 아니라 cooldown 칸이다]
//
//ITEM 의 주석에 "장비의 경우 강화레벨" 이라고 적혀 있고, 값을 내는
//GetItemValue() 와 GetEquipValue() 가 둘 다 그 칸을 본다. 전에는 여기서
//lv 만 갈아끼워서, 값을 내는 쪽이 안 보는 칸을 바꾸고 있었다. 그래서
//상세보기의 Lv1 -> Lv2 가 같은 수를 내놨다.
//
//두 칸이 늘 같이 움직인다는 보장이 없으므로 통째로 넣지 않고 차이만
//더한다. 지금 레벨을 물으면 지금 값이 그대로 나온다.
long long GetEquipPower(ITEM* it, int lv)
{
	ITEM tmp;
	int step;

	if (it == NULL)
		return 0;

	tmp = *it;
	tmp.lv = (unsigned char)lv;

	step = (int)it->cooldown + (lv - (int)it->lv);

	if (step < 0)
		step = 0;

	tmp.cooldown = (unsigned short)step;

	return GetItemValue(&tmp);
}

//가지고 있는 장비인가.
//
//레벨 0은 아직 안 얻은 것이다. 동료와 같은 규칙이다.
bool IsEquipOwned(ITEM* it)
{
	return it != NULL && it->type != EMPTY && it->lv > 0;
}

int GetItemStar(int type, int detail, int grade)
{
	int i;

	//---- 대포의 별 ----
	//
	//성 둘에 별 하나다. 1 · 2 성이 ★1, 3 · 4 성이 ★2 … 9 · 10 성이 ★5.
	//
	//표(itemStar)에 예순 줄을 적어 넣지 않는다. 식으로 두면 나중에 성이
	//둘 늘 때 ★6 이 저절로 따라온다 - 표면 그때 또 손대야 한다.
	//
	//detail 이 성 번호(0 부터)다.
	if (type == ITEM_CANNON)
		return Max(1, Min(detail, CASTLE_STAGE_CNT - 1) / 2 + 1);

	//---- 동료의 별도 이 표에 있다 ----
	//
	//한때 여기에 "동료는 이 표에 자리가 없다" 며 enemyData 의 별을 쓰는
	//분기를 넣었다. 틀렸다 - 아이템 표에는 ITEM_CREW 자리가 아흔여섯 칸
	//잡혀 있고(itemStartCnt[39] = 520, [40] = 616), 거기에 ★1 아홉 ·
	//★2 열 · … · ★6 열다섯으로 제대로 적혀 있다.
	//
	//enemyData 의 별은 동료 예순넷이 전부 1 이라, 그걸로 바꾸자 성 창고의
	//동료가 ★1 판 하나에 통째로 몰렸다.
	return itemStar[itemStartCnt[type] + detail] / 100;
	//for (i = 0; i < TOTAL_COLLECTIONS * COLLECTIONSITEMCNT; i++) {
	//	if (collectionData[i * COLLECTIONSDATASIZE + 0] == type && collectionData[i * COLLECTIONSDATASIZE + 1] == detail && collectionData[i * COLLECTIONSDATASIZE + 2] == grade)
	//		return collectionData[i * COLLECTIONSDATASIZE + 3] + 1;
	//}

	//return false;

	//switch (type) {
	//default:
	//	return detail + 1;

	//case ITEM_NECK:
	//	return (detail / 3) + 2;

	//case ITEM_RING:
	//	return (detail / 3) + 3;
	//}
}

int GetHighestCollections(int index)
{
	int i;
	int highest = 0;
	int star = collectionData[index * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + 0 * COLLECTIONSDATASIZE + 3];
	for (i = 1; i < COLLECTIONSITEMCNT; i++) {
		if (collectionData[index * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + i * COLLECTIONSDATASIZE + 3] > star) {
			star = collectionData[index * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + i * COLLECTIONSDATASIZE + 3];
			highest++;
		}
	}

	return highest;
}

//�� ������������ ����
int GetItemCount(int type, int detail, int grade)
{
	int i, j;

	for (i = 0, j = 0; i < GetMaxInven(); i++) {
		if (robin.inven[i].type == type && robin.inven[i].detail == detail && robin.inven[i].grade == grade) {
			j += Max(1, robin.inven[i].count);
		}
	}

	return j;
}

//�� ������ ���� �κ��丮 ������ ����ȭ�� ����Ǿ�� ��.
int GetItemLv(int type, int detail, int grade)
{
	int i, j;

	for (i = 0, j = 0; i < GetMaxInven(); i++) {
		if (robin.inven[i].type == type && robin.inven[i].detail == detail && robin.inven[i].grade == grade) {
			j = Max(0, robin.inven[i].cooldown);
			return j;
		}
	};

	return j;
}

//새로 얻은 장비를 자동으로 장착한다. 장착했으면 슬롯번호, 안 했으면 -1.
//
//판정 순서: 빈 슬롯 -> 별 -> 티어(detail) -> 등급(grade).
//예전에는 detail * TOTALGRADE + grade만 비교했는데, detail은 아이템 종류 안에서의 순번일 뿐
//강함의 척도가 아니다. 별이 낮은 후반 장비가 별이 높은 장비를 밀어내는 일이 생긴다.
//별을 먼저 보고, 별이 같을 때만 더 나중 티어(detail이 큰 쪽)를 고른다.
int SetStrongestEquip(int type, int detail, int grade)
{
	int slot = itemEquipSlot[type];
	int idx = GetInvenIdx(type, detail, grade);
	ITEM* cur;
	int curStar, newStar;

	//인벤에 없는 것을 장착하려 하면 &robin.inven[-1]로 배열 밖을 넘긴다.
	if (idx < 0)
		return -1;

	cur = &ao[PLAYER].equip[slot];

	//빈 슬롯이면 그냥 넣는다
	if (cur->type == EMPTY) {
		EquipItem(&ao[PLAYER], &robin.inven[idx]);
		return slot;
	}

	curStar = GetItemStar(cur->type, cur->detail, cur->grade);
	newStar = GetItemStar(type, detail, grade);

	//더 좋은 것일 때만 바꾼다. 그 외에는 손대지 않는다(강화해둔 장비를 지키기 위해).
	if (newStar > curStar
		|| (newStar == curStar && detail > cur->detail)
		|| (newStar == curStar && detail == cur->detail && grade > cur->grade)) {
		EquipItem(&ao[PLAYER], &robin.inven[idx]);
		return slot;
	}

	return -1;
}

int GetEquipSlot(int type, int detail, int grade)
{
	int i;
	OBJECT* pObj = &ao[PLAYER];

	for (i = 0; i < TOTALEQUIP; i++) {
		if (pObj->equip[i].type == EMPTY)
			continue;

		if (pObj->equip[i].type == type && pObj->equip[i].detail == detail && pObj->equip[i].grade == grade)
			return i;
	}

	return -1;
}


void BackUpEnemyObj(void)
{
	memcpy(&robin.enemyObj, &ao[ENEMY], sizeof(OBJECT) * MAXENEMY * MAXENEMYOBJ);
}

void CopyEnemyObj(void)
{
	int i;
	memcpy(&ao[ENEMY], &robin.enemyObj, sizeof(OBJECT) * MAXENEMY * MAXENEMYOBJ);
	for (i = 0; i < MAXENEMY * MAXENEMYOBJ; i++) {
		if (ao[ENEMY + i].active == true) {
			ao[ENEMY + i].x = ao[ENEMY + i].nx;
			ao[ENEMY + i].y = ao[ENEMY + i].ny;
			ao[ENEMY + i].turn = 0;
			ao[ENEMY + i].turnPosition = HERE;
			ao[ENEMY + i].frame = ao[ENEMY + i].jumpFrame = ao[ENEMY + i].mainFrame = ao[ENEMY + i].attackedFrame = 0;
			
		}
	}
}

int GetAttackEnemy(void)
{
	int i, j = ENEMY;
	long long bestCoolTime = MC_knlCurrentTimeStamp();

	for (i = ENEMY; i < NEUTRAL; i++) {
		if (ao[i].active == true && ao[i].dead == false && ao[i].coolTime > 0 && ao[i].coolTime < bestCoolTime && ao[i].hp < ao[i].maxhp) {
			bestCoolTime = ao[i].coolTime;
			j = i;
		}
	}

	return j;
}
//������Ʈ �ѹ��� ���� ����?������ Ȯ���ϴ� �Լ�
int GetEnemyBarIdx(int idx)
{
	int i, before_idx, after_idx, j = 0;
	//빈 바가 있고,
	//체력이 있고 ,
	before_idx = ao[ENEMY].mom;
	after_idx = 0;
	for (i = ENEMY; i <= idx; i++) {
		after_idx = ao[i].mom;
		if (before_idx != after_idx) {
			j++;
			before_idx = after_idx;
		}
	}
	return j;
}

int GetInvenIdx(int type, int detail, int grade)
{
	int i;

	for (i = 0; i < GetMaxInven(); i++) {
		if (robin.inven[i].type == EMPTY)
			continue;

		if (robin.inven[i].type == type && robin.inven[i].detail == detail && robin.inven[i].grade == grade)
			return i;
	}

	return -1;
}
//for문을 돌면서 콜렉션을 다 모았는데 아직 보상을 받지 않은 인덱스를 던진다.
int CollectionCheck(void)
{
	int i, j, k;
	int itemType, itemDetail, itemGrade;

	for (i = 0; i < TOTAL_COLLECTIONS; i++) {
		k = 0;
		for (j = 0; j < COLLECTIONSITEMCNT; j++) {
			itemType = collectionData[i * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + j * COLLECTIONSDATASIZE + 0];
			itemDetail = collectionData[i * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + j * COLLECTIONSDATASIZE + 1];
			itemGrade = collectionData[i * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + j * COLLECTIONSDATASIZE + 2];

			if (GetInvenIdx(itemType, itemDetail, itemGrade) != -1)
				k++;
		}
		//���� �̹��� ���� �������� 
		if (k == COLLECTIONSITEMCNT)
			return i;
	}

	return -1;
}

int GetCollectionIdx(int type, int detail, int grade)
{
	int i, j;
	for (i = 0; i < TOTAL_COLLECTIONS; i++) {
		for (j = 0; j < COLLECTIONSITEMCNT; j++) {
			if (collectionData[i * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + j * COLLECTIONSDATASIZE + 0] == type &&
				collectionData[i * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + j * COLLECTIONSDATASIZE + 1] == detail &&
				collectionData[i * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + j * COLLECTIONSDATASIZE + 2] == grade) {
				return i;
			}
		}
	}

	return false;
}

//다음 두가지 함수가 필요하다.
//1. 현재 컬렉션에 모든 장비가 획득된 상태인지.
//-> �̰��� ���� ���� ��ų�� Ȱ��ȭ�� �� �ִ� ���������� Ȯ���� �� �ִ�.
//2. 현재 컬렉션에 모든 장비가 획득되고 장비된 상태인지
//-> �̰��� ���� ���� ��ų�� �������?���������� Ȯ���� �� �ִ�.
//3. 컬렉션 중에 풀장착된 컬렉션이 있다면 이 컬렉션 인덱스를 리턴하는 
//->
bool IsCollectionFull(int collectionIdx)
{
	int i;
	int collectionsItemCnt = 0;

	for (i = 0; i < COLLECTIONSITEMCNT; i++) {
		if (GetItemCount(
			collectionData[collectionIdx * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + i * COLLECTIONSDATASIZE + 0],
			collectionData[collectionIdx * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + i * COLLECTIONSDATASIZE + 1],
			collectionData[collectionIdx * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + i * COLLECTIONSDATASIZE + 2]
		) > 0) {
			collectionsItemCnt++;
		}
	}

	if (collectionsItemCnt == COLLECTIONSITEMCNT)
		return true;
	return false;
}

bool IsCollectionFullEquiped(int collectionIdx)
{
	int i;
	int collectionsItemCnt = 0;

	for (i = 0; i < COLLECTIONSITEMCNT; i++) {
		if (GetEquipSlot(
			collectionData[collectionIdx * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + i * COLLECTIONSDATASIZE + 0],
			collectionData[collectionIdx * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + i * COLLECTIONSDATASIZE + 1],
			collectionData[collectionIdx * COLLECTIONSITEMCNT * COLLECTIONSDATASIZE + i * COLLECTIONSDATASIZE + 2]
		) > -1) {
			collectionsItemCnt++;
		}
	}

	if (collectionsItemCnt == COLLECTIONSITEMCNT)
		return true;
	return false;
}

int GetFullEquipedCollectionIdx(void)
{
	int i;

	for (i = 0; i < TOTAL_COLLECTIONS; i++) {
		if (IsCollectionFullEquiped(i) == true) {
			return i;
		}
	}

	return -1;
}
void EraseItem(ITEM* it)
{
	int i;
	int type = it->type;
	int detail = it->detail;
	const signed char* ucPtr = 0;

	switch (it->type) {
	case ITEM_SWORD:
	case ITEM_BOOMERANG:
	case ITEM_GUN:
		ucPtr = &rpVar2.itemWeapon[(it->type % 3) * 8 + it->detail];
		break;
	case ITEM_HELM:
	case ITEM_HAT:
	case ITEM_CAP:
		ucPtr = &rpVar2.itemHelm[(it->type % 3) * 8 + it->detail];
		break;
	case ITEM_ARMOR:
	case ITEM_VEST:
	case ITEM_COAT:
		ucPtr = &rpVar2.itemArmor[(it->type % 3) * 8 + it->detail];
		break;
	case ITEM_GUNTLET:
	case ITEM_ARMLET:
	case ITEM_GLOVE:
		ucPtr = &rpVar2.itemGlove[(it->type % 3) * 8 + it->detail];
		break;
	case ITEM_KILT:
	case ITEM_SKIRT:
	case ITEM_PANTS:
		ucPtr = &rpVar2.itemPants[(it->type % 3) * 8 + it->detail];
		break;
	case ITEM_GREAVES:
	case ITEM_SHOES:
	case ITEM_BOOTS:
		ucPtr = &rpVar2.itemBoots[(it->type % 3) * 8 + it->detail];
		break;
	case ITEM_NECK:
		ucPtr = &rpVar2.itemNeck[it->detail];
		break;
	case ITEM_RING:
		ucPtr = &rpVar2.itemRing[it->detail];
		break;
	}

	//if (ucPtr)
	//	*ucPtr = Max(0, *ucPtr - 1);

	memset(it, 0, sizeof(ITEM));

	it->type = EMPTY;

	for (i = 0; i < 12; i++)
		it->option[i][0] = EMPTYINT;

	for (i = 0; i < 6; i++)
		it->socket[i] = EMPTYINT;

	robin.count--;
	ArrangeInven();
}

void ArrangeInven(void)
{
	int i, j;
	int writeIdx = 0;

	std::vector<ITEM> tempInven(GetMaxInven());

	// 전체 초기화
	for (i = 0; i < GetMaxInven(); i++) {
		memset(&tempInven[i], 0, sizeof(ITEM));

		tempInven[i].type = EMPTY;

		for (j = 0; j < 12; j++)
			tempInven[i].option[j][0] = EMPTYINT;

		for (j = 0; j < 6; j++)
			tempInven[i].socket[j] = EMPTYINT;
	}

	// EMPTY가 아닌 아이템만 앞으로 복사
	for (i = 0; i < GetMaxInven(); i++) {
		if (robin.inven[i].type != EMPTY) {
			memcpy(&tempInven[writeIdx], &robin.inven[i], sizeof(ITEM));
			writeIdx++;
		}
	}

	robin.count = (unsigned short)Min(65535,writeIdx);

	// 정렬: type -> detail -> grade
	for (i = 0; i < writeIdx - 1; i++) {
		for (j = i + 1; j < writeIdx; j++) {

			bool swapFlag = false;

			if (tempInven[i].type > tempInven[j].type)
				swapFlag = true;
			else if (tempInven[i].type == tempInven[j].type) {
				if (tempInven[i].detail > tempInven[j].detail)
					swapFlag = true;
				else if (tempInven[i].detail == tempInven[j].detail) {
					if (tempInven[i].grade > tempInven[j].grade)
						swapFlag = true;
				}
			}

			if (swapFlag) {
				ITEM temp;
				memcpy(&temp, &tempInven[i], sizeof(ITEM));
				memcpy(&tempInven[i], &tempInven[j], sizeof(ITEM));
				memcpy(&tempInven[j], &temp, sizeof(ITEM));
			}
		}
	}

	// �ٽ� robin.inven�� �ݿ�
	for (i = 0; i < GetMaxInven(); i++) {
		memcpy(&robin.inven[i], &tempInven[i], sizeof(ITEM));
	}
}
int EquipCheck(OBJECT* pObj, ITEM* it)
{

	//return true;

	if (it->broken)
		return false;

	switch (it->type) {
	case ITEM_SWORD:
	case ITEM_HELM:
	case ITEM_ARMOR:
	case ITEM_GUNTLET:
	case ITEM_KILT:
	case ITEM_GREAVES:
		//robin.lv, robin.str
		if (pObj->type == ROBIN)
			return true;
		break;
	case ITEM_GUN:
	case ITEM_HAT:
	case ITEM_VEST:
	case ITEM_ARMLET:
	case ITEM_SKIRT:
	case ITEM_SHOES:
		//robin.lv, robin.agi
		if (pObj->type == DIANA)
			return true;
		break;
	case ITEM_BOOMERANG:
	case ITEM_CAP:
	case ITEM_COAT:
	case ITEM_GLOVE:
	case ITEM_PANTS:
	case ITEM_BOOTS:
		//robin.lv, robin.ints
		//if (pObj->lv >= it->requireLv && pObj->ps[PS_AGI] >= it->requireStat)
		if (pObj->type == MAXX)
			return true;
		break;
	case ITEM_NECK:
	case ITEM_RING:
		//robin.lv
		//if (pObj->lv >= it->requireLv)
		return true;
		break;
	case ITEM_GEM:
		return false;
	default:
		return false;
	}

	return false;
}

void EquipNewItem(OBJECT* pObj, ITEM* it)
{
	int tEquip = itemEquipSlot[it->type];
	int i;

	//�켱 ������ �� �ִ��� üũ
	if (!EquipCheck(pObj, it)) {
		if (it->broken)
			menuResult = 20;
		else
			menuResult = 40;

		return;
	}

	menuResult = 0;

	//�κ��丮�� �������� �����̱� ������ �׳� �������ش�.
	//���׷��̵带 �ϸ� �κ��丮�� ���׷��̵� ��Ű��, ���� �� �������� ���� �����Ǿ� �ִ� �Ŷ��?���������?�ѹ� �� ���ش�.

	//memcpy(&pObj->equip[tEquip], it, sizeof(ITEM));	//임시저장소에 있는것을 장비해준다.

	if (pObj->equip[tEquip].type == EMPTY) {
		//비어있으면 그냥 넣는다
		memcpy(&pObj->equip[tEquip], it, sizeof(ITEM));	//임시저장소에 있는것을 장비해준다.

		memset(it, 0, sizeof(ITEM));
		it->type = EMPTY;

		for (i = 0; i < 12; i++)
			it->option[i][0] = EMPTYINT;

		for (i = 0; i < 6; i++)
			it->socket[i] = EMPTYINT;
	}
	else {
		//차있으면 교체한다
		memcpy(&tempItem, it, sizeof(ITEM));	//인벤것을 임시 저장소에 넣고
		memcpy(it, &pObj->equip[tEquip], sizeof(ITEM));	//장비되어 있는것을 인벤으로 넣고
		memcpy(&pObj->equip[tEquip], &tempItem, sizeof(ITEM));	//임시저장소에 있는것을 장비해준다.
	}

	SetNpcEquip(it);

	//if (menuResult == 0 && drawHandle == MD_GAMEMENU) {
	menuAni = 12;
	hotKeyFrame = 100 + 7 + tEquip * 10;
	pObj->statUpFrame = 1;
	//pObj->buff[ = 1;
	PlayMusic(M_BUTTON);
	//}

	RefreshStat(pObj);

	if (GetObjFromPtr(pObj) == PLAYER)
		AddBar(&bar[BAR_COMBATPOWER], GetCombatPower(pObj) - (bar[BAR_COMBATPOWER].count + bar[BAR_COMBATPOWER].add), BARFRAME);

	SaveGame();

}

void EquipItem(OBJECT* pObj, ITEM* it)
{
	int tEquip = itemEquipSlot[it->type];
	int collectionIdx = GetCollectionIdx(it->type, it->detail, it->grade);
	int i;

	//�켱 ������ �� �ִ��� üũ
	if (!EquipCheck(pObj, it)) {
		if (it->broken)
			menuResult = 20;
		else
			menuResult = 40;

		return;
	}

	menuResult = 0;

	//�κ��丮�� �������� �����̱� ������ �׳� �������ش�.
	//���׷��̵带 �ϸ� �κ��丮�� ���׷��̵� ��Ű��, ���� �� �������� ���� �����Ǿ� �ִ� �Ŷ��?���������?�ѹ� �� ���ش�.

	memcpy(&pObj->equip[tEquip], it, sizeof(ITEM));	//임시저장소에 있는것을 장비해준다.
	/*
	if (pObj->equip[tEquip].type == EMPTY) {
		//비어있으면 그냥 넣는다
		memcpy(&pObj->equip[tEquip], it, sizeof(ITEM));	//임시저장소에 있는것을 장비해준다.

		memset(it, 0, sizeof(ITEM));
		it->type = EMPTY;

		for (i = 0; i < 12; i++)
			it->option[i][0] = EMPTYINT;

		for (i = 0; i < 6; i++)
			it->socket[i] = EMPTYINT;

		robin.count--;
	}
	else {
		//차있으면 교체한다
		memcpy(&tempItem, it, sizeof(ITEM));	//인벤것을 임시 저장소에 넣고
		memcpy(it, &pObj->equip[tEquip], sizeof(ITEM));	//장비되어 있는것을 인벤으로 넣고
		memcpy(&pObj->equip[tEquip], &tempItem, sizeof(ITEM));	//임시저장소에 있는것을 장비해준다.
	}
	*/

	SetNpcEquip(it);

	//if (menuResult == 0 && drawHandle == MD_GAMEMENU) {
	menuAni = 12;
	hotKeyFrame = 100 + 7 + tEquip * 10;
	//pObj->statUpFrame = 1;
	//pObj->buff[ = 1;
	PlayMusic(M_BUTTON);
	//}

	RefreshStat(pObj);

	if (GetObjFromPtr(pObj) == PLAYER)
		AddBar(&bar[BAR_COMBATPOWER], GetCombatPower(pObj) - (bar[BAR_COMBATPOWER].count + bar[BAR_COMBATPOWER].add), BARFRAME);

	ArrangeInven();

	//장착한 캐릭터를 잠깐 당겨 본다. 장비가 바뀐 모습이 바로 보여야 손맛이 산다.
	RequestFocusZoom(GetObjFromPtr(pObj), FOCUSPRI_EQUIP);

	SaveGame();

}

//���� ��Ţ�� �ִ� ���?�κ��丮�� �ְ� ��Ţ�����͸� �����ϸ鼭 �̹����� �����ش�.
void UnEquipItem(OBJECT* pObj, ITEM* it)
{
 if(!pObj||!it||it->type==EMPTY||!IsEquipItemType(it->type))return;
 // Equipment remains in inventory; removing its worn copy needs no free slot.
 // Keep its original type for effect cleanup instead of indexing EMPTY (255).
 ITEM previous=*it;
 memset(it,0,sizeof(ITEM));it->type=EMPTY;
 for(int i=0;i<12;++i)it->option[i][0]=EMPTYINT;
 for(int i=0;i<6;++i)it->socket[i]=EMPTYINT;
 UnEquipEffect(pObj,&previous);UiAttentionInvalidate();SaveGame();
}

bool UnequipEquipmentInventory(int index)
{
 if(index<0||index>=GetMaxInven())return false;
 const auto& owned=robin.inven[index];
 if(owned.type==EMPTY||!IsEquipItemType(owned.type)||owned.count<=0)return false;
 const int slot=itemEquipSlot[owned.type];if(slot<0||slot>=TOTALEQUIP)return false;
 auto& worn=ao[PLAYER].equip[slot];
 if(worn.type==EMPTY||worn.id!=owned.id)return false;
 UnEquipItem(&ao[PLAYER],&worn);return true;
}

void UnEquipEffect(OBJECT* pObj, ITEM* it)
{
	int i;

	//������ ���?
	if (itemEquipSlot[it->type] == EQUIP_WEAPON) {
		//공격을 중단시킨다.
		pObj->attack = false;
#ifdef ONEHEARTONEATTACK
		//turnPosition = COMING;
#ifndef WARIGARI
		//if (autoPlay == true && drawHandle == MD_PLAY) {
		//	BoxOpen();
		//}
#endif
#endif
	}
	//������ ���?
	else if (itemEquipSlot[it->type] == EQUIP_RING) {
		//단축슬롯에서 삭제한다.
		for (i = 0; i < MAXHOTKEY; i++) {
			if (pObj->hotKey[i].type == HOTKEY_RING)
				FreeHotKey(pObj, i);
		}
	}

	SetNpcEquip(it);

	RefreshStat(pObj);
}

void UseRing(OBJECT* pObj, int idx)
{
	ITEM* it = GetItemPtr(idx);
	signed int* debuf = pObj->debuf;
	int i, j, useV = 0;
	int valueDiv10 = it->value / 10;

	switch (it->detail) {
	case ITEM_RING0:	//사신의 반지(저주 제거)
		useV = CURSE;
#ifdef USERINGFORALL
		for (i = PLAYER; i < PLAYERALL; i++)
			if (ao[i].active == true && ao[i].dead == false)
				ao[i].statusRestore = 1;
#else
		pObj->statusRestore = 1;
#endif
		break;
	case ITEM_RING1:	//������ ����(�Ǹ� ����)
		useV = BLIND;
#ifdef USERINGFORALL
		for (i = PLAYER; i < PLAYERALL; i++)
			if (ao[i].active == true && ao[i].dead == false)
				ao[i].statusRestore = 1;
#else
		pObj->statusRestore = 1;
#endif
		break;
	case ITEM_RING2:	//�ð��� ����(���� ����)
		useV = STUN;
#ifdef USERINGFORALL
		for (i = PLAYER; i < PLAYERALL; i++)
			if (ao[i].active == true && ao[i].dead == false)
				ao[i].statusRestore = 1;
#else
		pObj->statusRestore = 1;
#endif
		break;
	case ITEM_RING3:	//�ع��� ����(���ο� ����)
		useV = SLOW;
#ifdef USERINGFORALL
		for (i = PLAYER; i < PLAYERALL; i++)
			if (ao[i].active == true && ao[i].dead == false) {
				ao[i].statusRestore = 1;
			}
#else
		pObj->statusRestore = 1;
#endif
		break;
	case ITEM_RING4:	//산호석 반지(독 제거)
		useV = POISON;
#ifdef USERINGFORALL
		for (i = PLAYER; i < PLAYERALL; i++)
			if (ao[i].active == true && ao[i].dead == false)
				ao[i].statusRestore = 1;
#else
		pObj->statusRestore = 1;
#endif
		break;
	case ITEM_RING5:	//생환의 반지(체력 회복)
#ifdef USERINGFORALL
		for (i = PLAYER; i < PLAYERALL; i++)
			if (ao[i].active == true && ao[i].dead == false) {
				ao[i].ringValue[ITEM_RING5] = Min(ao[i].ps[PS_HP], ao[i].hp + UpDiv(it->value * (100 + ao[i].ps[PS_POTION]), 100));
				ao[i].hp = Min(ao[i].ps[PS_HP], ao[i].hp + UpDiv(it->value * (100 + ao[i].ps[PS_POTION]), 100));
				ao[i].hpRestore = 1;
			}
#else
		pObj->hp = Min(pObj->ps[PS_HP], pObj->hp + UpDiv(it->value * (100 + pObj->ps[PS_POTION]), 100));
		pObj->hpRestore = 1;
#endif
		break;
	case ITEM_RING6:	//희생의 반지(마력 회복x 물리데미지 흡수 증가)
		//|e���� |i%d%%|jȮ���� �߰�Ÿ��
	//	pObj->mp = Min(pObj->ps[PS_MP], pObj->mp + UpDiv(it->value * (100 + pObj->ps[PS_POTION]), 100));
	//	pObj->mpRestore = 1;
		useV = INC_EXTRA_RING;
#ifdef USERINGFORALL
		for (i = PLAYER; i < PLAYERALL; i++)
			if (ao[i].active == true && ao[i].dead == false) {
				ao[i].ringValue[ITEM_RING6] = UpDiv(ringOption[it->detail * RINGOPTIONDATASIZE + 2] * 12 * (100 + ao[i].ps[PS_BUFF]), 100);
				ActivateBuff(&ao[i], useV, ao[i].ringValue[ITEM_RING6]);
				ao[i].mpRestore = 1;//마나회복 효과지만 추가타격 효과로 일단 씀
				RefreshStat(&ao[i]);
			}
#else
		ActivateBuff(pObj, useV, UpDiv(ringOption[it->detail * RINGOPTIONDATASIZE + 2] * 12 * (100 + pObj->ps[PS_BUFF]), 100));
		RefreshStat(pObj);
#endif
		break;
	case ITEM_RING16:	//��ȭ�� ����(��ų ���� �ð� ����)
#ifdef USERINGFORALL
		for (i = PLAYER; i < PLAYERALL; i++)
			if (ao[i].active == true && ao[i].dead == false)
				for (j = 0; j < MAXHOTKEY; j++) {
					if (ao[i].hotKey[j].type != HOTKEY_NOTHING && ao[i].hotKey[j].frame)
						ao[i].ringValue[ITEM_RING16] = (ao[i].hotKey[j].frame * it->value) / 100;
					ao[i].hotKey[j].frame = ao[i].ringValue[ITEM_RING16];
				}
#else
		for (i = 0; i < MAXHOTKEY; i++) {
			if (pObj->hotKey[i].type != HOTKEY_NOTHING && pObj->hotKey[i].frame)
				pObj->hotKey[i].frame = (pObj->hotKey[i].frame * it->value) / 100;
		}
#endif
		break;
	default:
		//case ITEM_RING7:	//폭주의 반지(공격력 증가)
		//case ITEM_RING8:	//골렘의 반지(방어도 증가)
		//case ITEM_RING9:	//광대의 반지(회피 증가)
		//case ITEM_RING10:	//������ ����(���� ����)
		//case ITEM_RING11:	//�ų��� ����(���� ����)
		//case ITEM_RING12:	//광포의 반지(기절공격 증가)
		//case ITEM_RING13:	//������ ����(ġ��Ÿ ����)
		//case ITEM_RING14:	//궁극의 반지(치명타 데미지 증가)
		//case ITEM_RING15:	//������ ����(�� ���?���� ����)
#ifdef USERINGFORALL
		for (i = PLAYER; i < PLAYERALL; i++)
			if (ao[i].active == true && ao[i].dead == false) {
				if (it->detail == ITEM_RING9) {//������ ����(37)//|e���� |bȸ�� |i%d%% |b����
					ao[i].mpRestore = 1;
				}
				else if (it->detail == ITEM_RING10) {//������ ����(38)//|e���� |b��������?���?|i%d%% |b����
					ao[i].mpDrain = 1;
				}
				else if (it->detail == ITEM_RING15) {//������ ����(43)//|en.���� |b��������?|i%d
					ao[i].hpDrain = 1;
				}
			}
#endif
		useV = (it->detail - ITEM_RING7) + INC_DAMAGE_RING;
		break;
	case ITEM_RING17:	//�����?����(����ġ ȹ��)
		useV = INC_EXP_RING;
		break;
	}

	if (useV) {
		switch (it->detail) {
		case ITEM_RING3:	//�ع��� ����(31)//|e����|i%d%%|jȮ���� �����̻�����
#ifdef RINGERASEALLDEBUF
#ifdef USERINGFORALL
			for (i = PLAYER; i < PLAYERALL; i++)
				if (ao[i].active == true && ao[i].dead == false)
					if (pObj->equip[EQUIP_RING].value > Random(1000)) {
						ao[i].ringValue[ITEM_RING3] = pObj->equip[EQUIP_RING].value;//ȸ���� �����ϸ�
						for (j = 0; j < TOTALDEBUF; j++)
							ao[i].debuf[j] = 0;
					}
					else
						ao[i].ringValue[ITEM_RING3] = 1;//ȸ���� �����ϸ�
#else
			if (Random(100) < it->value)
				for (j = 0; j < TOTALDEBUF; j++)
					pObj->debuf[j] = 0;
#endif
#else
			if (Random(100) < it->value && debuf[useV])
				debuf[useV] = 0;
#endif
			break;
		case ITEM_RING0:	//사신의 반지(28)
		case ITEM_RING1:	//통찰의 반지(29)
		case ITEM_RING2:	//�ð��� ����(30)
		case ITEM_RING4:	//산호석 반지(32)
#ifdef USERINGFORALL
			for (i = PLAYER; i < PLAYERALL; i++)
				if (ao[i].active == true && ao[i].dead == false)
					if (Random(100) < valueDiv10 && ao[i].debuf[useV])
						ao[i].debuf[useV] = 0;
#else
			if (Random(100) < it->value && debuf[useV])
				debuf[useV] = 0;
#endif
			break;
		case ITEM_RING5:	//��ȯ�� ����(33)//|e���� |jHP |i%d |jȸ��
			break;

		case ITEM_RING6:	//�����?����(34)//|e���� |i%d%%|jȮ���� �߰�Ÿ��
		case ITEM_RING7:	//폭주의 반지(35)
		case ITEM_RING8:	//골렘의 반지(36)
		case ITEM_RING9:	//������ ����(37)//|e���� |jȸ�� |i%d%%|j����
		case ITEM_RING10:	//������ ����(38)//|e����|j��������?���?i%d%%|j����
		case ITEM_RING11:	//�ų��� ����(39)
		case ITEM_RING12:	//광포의 반지(40)
		case ITEM_RING13:	//������ ����(41)
		case ITEM_RING14:	//궁극의 반지(42)
		case ITEM_RING15:	//������ ����(43)//|e���� |j��������?-|i%d
		case ITEM_RING16:	//��ȭ�� ����(44)
		case ITEM_RING17:	//�����?����(45)
#ifdef USERINGFORALL
			for (i = PLAYER; i < PLAYERALL; i++)
				if (ao[i].active == true && ao[i].dead == false) {
					ActivateBuff(&ao[i], useV, UpDiv(valueDiv10 * (100 + pObj->ps[PS_BUFF]), 100));
					ao[i].ringValue[it->detail] = ao[i].buff[useV] * 10;
					RefreshStat(pObj);
				}
#else
			ActivateBuff(pObj, useV, UpDiv(ringOption[it->detail * RINGOPTIONDATASIZE + 2] * 12 * (100 + pObj->ps[PS_BUFF]), 100));
			RefreshStat(pObj);
#endif
			break;
		}
	}

	pObj->hotKey[pObj->currentSkill].frame = pObj->hotKey[pObj->currentSkill].inven;

}

void SetHotKey(OBJECT* pObj, int type, int idx, int where)
{
	int i;

	FreeHotKey(pObj, where);

	//단축정보 입력
	pObj->hotKey[where].type = type;
	pObj->hotKey[where].idx = idx;
	pObj->hotKey[where].frame = 0;

	switch (type) {
	case HOTKEY_SKILL:
		pObj->hotKey[where].inven = RoundDiv(SkillCooldown(pObj->hotKey[where].idx) * (100 - pObj->ps[PS_DELAY]), 100);
		if (pObj->hotKey[where].idx == SKILL_MAXX16) {
			pObj->hotKey[where].inven -= GetSkillValue(GetObjFromPtr(pObj), SKILL_MAXX16);
		}
		pObj->hotKey[where].frame = pObj->hotKey[where].inven;
		//TEST
		//pObj->hotKey[where].frame = 0;
		//TEST
		break;
	case HOTKEY_RING:
		pObj->hotKey[where].inven = ringOption[pObj->equip[EQUIP_RING].detail * RINGOPTIONDATASIZE + 3 + Min(3, pObj->equip[EQUIP_RING].grade)] * FPS * 20;
		break;
	case HOTKEY_ITEM:
		pObj->hotKey[where].idx = robin.inven[idx].detail;
		pObj->hotKey[where].inven = idx;
		break;
	}

	//���� ��ų�� ����Ű�� �����Ǿ����� �˻�
	for (i = 0; i < MAXHOTKEY; i++) {
		if (i != where && pObj->hotKey[i].type == type) {
			if (type == HOTKEY_ITEM) {
				//���� ��ų�� �ִ°��?���������ش�
				if (pObj->hotKey[i].idx == pObj->hotKey[where].idx)
					FreeHotKey(pObj, i);
			}
			else {
				//���� ��ų�� �ִ°��?���������ش�
				if (pObj->hotKey[i].idx == idx)
					FreeHotKey(pObj, i);
			}
		}
	}

	if (GetObjFromPtr(pObj) == PLAYER) {
		hotKeyFrame = where * 10 + 7;
	}
}

void FreeHotKey(OBJECT* pObj, int where)
{
	if (pObj->hotKey[where].type == HOTKEY_RING) {
		int i;

		//����ȿ���� �����ش�.
		for (i = INC_DAMAGE_RING; i < INC_DAMAGE_ARENA; i++)
		{
			pObj->buff[i] = 0;
			pObj->buffRemainTurn[i] = 0;
			pObj->buffRemainUse[i] = 0;
		}

		if (pObj->attack == ATTACK_MAGIC) {
			pObj->attack = false;
#ifdef ONEHEARTONEATTACK
			pObj->turnPosition = COMING;
#ifndef WARIGARI
			if (autoPlay == true && drawHandle == MD_PLAY) {
				BoxOpen();

			}
#endif
#endif
		}

		RefreshStat(pObj);
	}

	memset(&pObj->hotKey[where], 0, sizeof(HOTKEY));
}

int GetItemValue(ITEM* it)
{
	int i;
	long long int value, tv1, tv2;
	int* ucPtr = &it->option[0][0];

	value = it->value;

	if (it->type < ITEM_NECK) {
		if (it->cooldown) {
			if (value < 10)
				value += it->cooldown;
			else
				value = RoundDiv(value * (100 + it->cooldown * 10), 100);
		}
	}
	switch (it->type) {
	case ITEM_SWORD:
	case ITEM_GUN:
	case ITEM_BOOMERANG:
		tv1 = 100, tv2 = 0;

		for (i = 0; i < TOTALOPTION; i++, ucPtr += 2) {
			if (*ucPtr <= PREFIX_BOOMERANG_DMG)
				tv1 += *(ucPtr + 1);
			else if (*ucPtr >= SUFFIX_WEAPON_DMG && *ucPtr <= SUFFIX_BOOMERANG_DMG)
				tv2 += *(ucPtr + 1);
		}

		value = RoundDiv((RoundDiv(value * tv1, 100) + tv2) * (100), 100);
		break;
	default:
		if (it->type < ITEM_WASTE) {
			for (i = 0, tv1 = 100, tv2 = 0; i < 6; i++, ucPtr += 2) {
				if (*ucPtr == PREFIX_ARMOR)
					tv1 += *(ucPtr + 1);
				else if (*ucPtr == SUFFIX_ARMOR)
					tv2 += *(ucPtr + 1);
			}

			for (i = 0; i < 6; i++) {
				if (it->socket[i] != EMPTYINT && it->socket[i] % 10 == ITEM_GEM_EMERALD)
					tv2 += (it->socket[i] / 10 + 2) * 2;
			}

			value = RoundDiv(value * tv1, 100) + tv2;
		}
		break;
	case ITEM_NECK:
		break;
	case ITEM_RING:
		break;
	case ITEM_GEM:
		break;
	case ITEM_RECIPE:
		break;
	case ITEM_NETITEM:
		break;
	}

	return value;

}

void SetItemString(ITEM* it, int addDetail, int addCool)
{
	long long int value, tv1, tv2;
	int i;
	int* ucPtr = &it->option[0][0];

	if (it->type == EMPTY)
		return;

	memset(tempStr, 0, sizeof(tempStr));

	if (shopType == SHOPTYPE_QUICK && menuFocus < 100 && shopDesc[scS[MENU_SHOP] * 4 + menuFocus]) {
		sprintf(tempStr, "%s", TEXTPTR(shopDesc[scS[MENU_SHOP] * 4 + menuFocus]));
		//가격 텍스트 합성
		SetNetString(it);
	}
	else {
		switch (it->type) {
		case ITEM_QUEST:
		default:
			//�������� ������ ���?�ִ� �������� ��ų�?�Ĵ� ����â�� ���?
			if (menuDepth == 2 && shopType != SHOPTYPE_CRAFT && it->type >= ITEM_WASTE && it->type < ITEM_RECIPE) {
				memset(dmgStr, 0, 100);
				sprintf(dmgStr, textId[TEXT_SHOP_COUNT], it->name, menuItemCount);
			}
			temp = TEXT_ITEMDESC_START + GetItemName(it->type, it->detail + addDetail, it->grade);
			sprintf(tempStr, "%s", TEXTPTR(temp));
			break;
		case ITEM_RING:
			//쿨타임
			memset(dmgStr, 0, 100);
			sprintf(dmgStr, TEXTPTR(TEXT_COOLTIME), ringOption[it->detail * RINGOPTIONDATASIZE + 3 + Min(3, it->grade)] * 10);

			temp = TEXT_ITEMDESC_START + (it->set >= SET_RA1 ? TEXT_ITEMDESC_NECK - TEXT_ITEMDESC_START + it->detail + 28 : GetItemName(it->type, it->detail, it->grade));
			sprintf(tempStr, TEXTPTR(temp), dmgStr);
			break;
		case ITEM_RECIPE:
			temp = TEXT_ITEMNAME_START + GetItemName(it->detail >> 3, it->detail & 0x07, it->grade + 1);

			switch (it->grade) {
			default:
				sprintf(tempStr, "|b%s %s|b%s", TEXTPTR(TEXT_SUPERIOR + it->grade), TEXTPTR(temp), TEXTPTR(TEXT_ITEMDESC_RECIPE));
				tempStr[1] = itemColorText[it->grade + 1];
				break;
			case GRADE_RARE:
				sprintf(tempStr, "|q%s:|i%s|b%s", TEXTPTR(TEXT_SETNAME_START + (it->set % 100)), TEXTPTR(temp), TEXTPTR(TEXT_ITEMDESC_RECIPE));
				break;
#ifdef SETITEM
			case GRADE_SET:
				sprintf(tempStr, "|g%s|b%s", TEXTPTR(temp), TEXTPTR(TEXT_ITEMDESC_RECIPE));
				break;
#endif
			}

			break;
		case ITEM_NETITEM:
			//�������� ������ ���?�ִ� �������� ��ų�?�Ĵ� ����â�� ���?
			if (menuDepth == 2 && menuItemCount > 1) {
				memset(dmgStr, 0, 100);
				sprintf(dmgStr, textId[TEXT_SHOP_COUNT], it->name, menuItemCount);
			}

			temp = TEXT_ITEMDESC_START + GetItemName(it->type, it->detail, it->grade);

			if (it->detail == ITEM_NET_EXPORB)
				sprintf(tempStr, TEXTPTR(temp), it->lv);
			else
				sprintf(tempStr, "%s", TEXTPTR(temp));
			break;
		}

	}

	isT = 0;
	isC = 0;

	//��ȭ�� ���� �⺻�� ����
	value = it->value;



	memset(dmgStr, 0, 100);
	//memset(dmgSubStr, 0, 100);

	if (it->type < ITEM_NECK) {
		if (it->cooldown) {
			if (value < 10)
				value += it->cooldown;
			else
				value = RoundDiv(value * (100 + it->cooldown * 10), 100);
		}
		//if (addDetail) {
		//	value = itemUpgradeValue[it->type * TOTAL_COLLECTIONS * (ITEMMAXLEVEL + 1) + (it->detail + addDetail) * TOTALGRADE * (ITEMMAXLEVEL + 1) + it->grade * (ITEMMAXLEVEL + 1) + it->cooldown];
		//}
		//else {
		//	value = itemUpgradeValue[it->type * TOTAL_COLLECTIONS * (ITEMMAXLEVEL + 1) + (it->detail) * TOTALGRADE * (ITEMMAXLEVEL + 1) + it->grade * (ITEMMAXLEVEL + 1) + it->cooldown + addCool];
		//}
	}

	switch (it->type) {
	case ITEM_SWORD:
	case ITEM_GUN:
	case ITEM_BOOMERANG:
		//���� �������� ������ ���?
		//if (it == &robin.charDatap[pObj->type].equip[EQUIP_WEAPON]) {
		//	tv1 = robin.ps[PS_DMGMOD];
		//	tv2 = robin.ps[PS_DMGADD];

		//	//if (it->cooldown && drawHandle == MD_GAMEMENU)
		//	//	sprintf(dmgStr, "|b%d~%d |p[lv %d]", RoundDiv(robin.ps[PS_WEAPONDMG] * (100 - weaponRange[it->type]), 100), RoundDiv(robin.ps[PS_WEAPONDMG] * (100 + weaponRange[it->type]), 100), it->cooldown);
		//	//else
		//		sprintf(dmgStr, "|b%d~%d", RoundDiv(robin.ps[PS_WEAPONDMG] * (100 - weaponRange[it->type]), 100), RoundDiv(robin.ps[PS_WEAPONDMG] * (100 + weaponRange[it->type]), 100));
		//}
		//else {
		tv1 = 100, tv2 = 0;

		for (i = 0; i < TOTALOPTION; i++, ucPtr += 2) {
			if (*ucPtr <= PREFIX_BOOMERANG_DMG)
				tv1 += *(ucPtr + 1);
			else if (*ucPtr >= SUFFIX_WEAPON_DMG && *ucPtr <= SUFFIX_BOOMERANG_DMG)
				tv2 += *(ucPtr + 1);
		}

		//sprintf(dmgStr, "|b%lld ~ %lld", RoundDiv((RoundDiv(value * tv1, 100) + tv2) * (100 - weaponRange[it->type]), 100), RoundDiv((RoundDiv(value * tv1, 100) + tv2) * (100 + weaponRange[it->type]), 100));
		sprintf(dmgStr, "|b%lld", RoundDiv((RoundDiv(value * tv1, 100) + tv2) * (100), 100));
		if (tv1 > 100 || tv2 > 0 || it->cooldown)
			dmgStr[1] = 'e';

		isT += 54 * _2X;
		break;
	default:
		if (it->type < ITEM_WASTE) {
			for (i = 0, tv1 = 100, tv2 = 0; i < 6; i++, ucPtr += 2) {
				if (*ucPtr == PREFIX_ARMOR)
					tv1 += *(ucPtr + 1);
				else if (*ucPtr == SUFFIX_ARMOR)
					tv2 += *(ucPtr + 1);
			}

			for (i = 0; i < 6; i++) {
				if (it->socket[i] != EMPTYINT && it->socket[i] % 10 == ITEM_GEM_EMERALD)
					tv2 += (it->socket[i] / 10 + 2) * 2;
			}

			sprintf(dmgStr, "|e%lld", RoundDiv(value * tv1, 100) + tv2);
			if (tv1 == 100 && tv2 == 0 && it->cooldown == 0)
				dmgStr[1] = 'b';

			isT += 54 * _2X;
		}
		break;
	case ITEM_NECK:
		temp = TEXT_PREFIX_DESC + neckOption[it->detail * NECKOPTIONDATASIZE + 1];
		sprintf(dmgStr, TEXTPTR(temp), it->value);
		break;
	case ITEM_RING:
		temp = TEXT_RING_OPTION + it->detail;
		sprintf(dmgStr, TEXTPTR(temp), it->value);
		break;
	case ITEM_GEM:
		memset(optionStr[0], 0, 50);
		sprintf(optionStr[0], TEXTPTR(TEXT_PREFIX_DESC + *ucPtr), *(ucPtr + 1));

		memset(recipeName, 0, sizeof(recipeName));
		sprintf(recipeName, "%s:%s", it->name, optionStr[0]);
		break;
	case ITEM_RECIPE:
		memset(dmgStr, 0, 100);
		value = MakeItemValue(it->detail >> 3, it->detail & 0x07, it->grade + 1, 0);

		if (it->detail >> 3 < ITEM_HELM)
			sprintf(dmgStr, "|b%lld - %lld", RoundDiv(value * (100 - weaponRange[it->detail >> 3]), 100), RoundDiv(value * (100 + weaponRange[it->detail >> 3]), 100));
		else
			sprintf(dmgStr, "|b%lld", value);

		memset(recipeDesc, 0, sizeof(recipeDesc));
		sprintf(recipeDesc, textId[TEXT_SPACE_GOLD_COUNT], itemPrice[itemStartCnt[it->detail >> 3] + (it->detail & 0x07)] / 2);
		break;
	case ITEM_NETITEM:
		SetNetString(it);
		break;
	}

	SetItemString_Gem(it);
}

void SetItemString_Gem(ITEM* it)
{
	int i, j, value;
	int valueInt;
	float valueFloat;
	unsigned char mark[12];
	unsigned char gem[6];
	const int* ucPtr;

	if (it->type < ITEM_GEM) {
		//보석 효과
		memset(gem, 0, sizeof(gem));
		memset(gemStr, 0, sizeof(gemStr));

		for (i = 0; i < 6; i++) {
			if (it->socket[i] != EMPTYINT)
				gem[it->socket[i] % 10] += it->socket[i] / 10 + 2;
		}

		memset(mark, 0, 12);

		ucPtr = &it->option[0][0];

		for (i = 0; i < 12; i++, ucPtr += 2) {
			memset(optionStr[i], 0, 50);

			if (*ucPtr != EMPTYINT && mark[i] == 0) {
				int* tPtr = &it->option[i + 1][0];

				mark[i] = 1;
				value = *(ucPtr + 1);

				for (j = i + 1; j < 12; j++, tPtr += 2) {
					if (*tPtr == *ucPtr || (*tPtr == PREFIX_LUCK && *ucPtr == SUFFIX_LUCK) || (*tPtr == SUFFIX_LUCK && *ucPtr == PREFIX_LUCK) || (*tPtr == PREFIX_GOLD && *ucPtr == SUFFIX_GOLD) || (*tPtr == SUFFIX_GOLD && *ucPtr == PREFIX_GOLD) || (*tPtr == PREFIX_EXP && *ucPtr == SUFFIX_EXP) || (*tPtr == SUFFIX_EXP && *ucPtr == PREFIX_EXP)) {
						mark[j] = 1;
						value += *(tPtr + 1);
					}
				}

				switch (*ucPtr) {
				case PREFIX_FIRE_REGIST:
				case PREFIX_FROST_REGIST:
				case PREFIX_THUNDER_REGIST:
				case PREFIX_HOLY_REGIST:
				case PREFIX_DARK_REGIST:
					value += gem[*ucPtr - PREFIX_FIRE_REGIST];
					gem[*ucPtr - PREFIX_FIRE_REGIST] = 0;
					break;
				case SUFFIX_ARMOR:
					value += gem[5] * 2;
					gem[5] = 0;
					break;
				}

				/*
				switch (*ucPtr) {
				case PREFIX_AGI:
				case PREFIX_INT:
					temp = TEXT_PREFIX_DESC_SEP + *ucPtr * 2;
					valueFloat = value / 100;
					sprintf(optionStr[i], "%s |e%.2f %s", TEXTPTR(temp), valueFloat, TEXTPTR(temp + 1));
					//sprintf(optionStr[i], TEXTPTR(temp), (float)(Abs(ao[idx].ps[optionInfo[i * 2]])) / 100);
					break;
				case PREFIX_ARMOR:
				case SUFFIX_ARMOR:
				case PREFIX_SKILLDMG:
				case PREFIX_DEFENSE:
				case PREFIX_BUFF:
				case SUFFIX_DELAY:
					temp = TEXT_PREFIX_DESC_SEP + *ucPtr * 2;
					valueFloat = (float)(Abs(value)) / 10;
					sprintf(optionStr[i], "%s |e%.1f%% %s", TEXTPTR(temp), valueFloat, TEXTPTR(temp + 1));
					//sprintf(optionStr[i], TEXTPTR(temp), (float)Abs(ao[idx].ps[optionInfo[i * 2]]) / 10);
					break;
				case PREFIX_CRITICAL:
				case PREFIX_PIERCE:
				case PREFIX_EXTRA:
				case SUFFIX_CRITICAL:
				case SUFFIX_EVASION:
					temp = TEXT_PREFIX_DESC_SEP + *ucPtr * 2;
					valueFloat = (float)(Abs(value));
					sprintf(optionStr[i], "%s |e%.1f%% %s", TEXTPTR(temp), valueFloat, TEXTPTR(temp + 1));
					//sprintf(optionStr[i], TEXTPTR(temp), (float)Abs(ao[idx].ps[optionInfo[i * 2]]) / 10);
					break;
				case PREFIX_VIT:
					temp = TEXT_PREFIX_DESC_SEP + *ucPtr * 2;
					valueFloat = Abs(value) - defaultStat[3 * 0 + it->type % 3];
					sprintf(optionStr[i], "%s |e%f %s", TEXTPTR(temp), valueInt, TEXTPTR(temp + 1));
					//sprintf(optionStr[i], TEXTPTR(temp), Abs(ao[idx].ps[optionInfo[i * 2]]) - defaultStat[3 * 0 + ao[idx].type]);
					break;
					//�ƹ��͵� ���� ���?
				case SUFFIX_ENEMYREGEN:
				case SUFFIX_POISON_IMMUNE:
				case SUFFIX_BLIND_IMMUNE:
				case SUFFIX_SLOW_IMMUNE:
				case SUFFIX_CURSE_IMMUNE:
				case SUFFIX_STUN_IMMUNE:
				case SUFFIX_ALWAYSCURSE:
					temp = TEXT_PREFIX_DESC_SEP + *ucPtr * 2;
					sprintf(optionStr[i], "%s", TEXTPTR(temp));
					//sprintf(optionStr[i], TEXTPTR(temp), Abs(ao[idx].ps[optionInfo[i * 2]]));
					break;
					//���밪�� ���?
				case PREFIX_STR:
				case PREFIX_FIRE_REGIST:
				case PREFIX_FROST_REGIST:
				case PREFIX_THUNDER_REGIST:
				case PREFIX_HOLY_REGIST:
				case PREFIX_DARK_REGIST:
				case PREFIX_HPRESTORE:
				case PREFIX_MPRESTORE:

				case SUFFIX_WEAPON_DMG:
				case SUFFIX_SWORD_DMG:
				case SUFFIX_GUN_DMG:
				case SUFFIX_STAT:
				case SUFFIX_HP:
				case SUFFIX_MP:
				case SUFFIX_ALLREGIST:
				case SUFFIX_SKILL:

				case SUFFIX_HPDECREASE:
				case SUFFIX_MINUSARMOR:
				case SUFFIX_MINUSHP:
				case SUFFIX_MINUSMP:
				case SUFFIX_MINUSREGIST:
				case SUFFIX_MINUSINT:
				case SUFFIX_MINUSSTR:
				case SUFFIX_MINUSAGI:
				case SUFFIX_MINUSSKILL:
					temp = TEXT_PREFIX_DESC_SEP + *ucPtr * 2;
					valueFloat = Abs(value);
					sprintf(optionStr[i], "%s |e%.0f %s", TEXTPTR(temp), valueFloat, TEXTPTR(temp + 1));

					//sprintf(optionStr[i], "%s |e%ld% %s", TEXTPTR(temp), valueInt, TEXTPTR(temp + 1));
					//sprintf(optionStr[i], TEXTPTR(temp), Abs(ao[idx].ps[optionInfo[i * 2]]));
					break;
					//%�� ���?
				default:
					temp = TEXT_PREFIX_DESC_SEP + *ucPtr * 2;
					//valueInt = Abs(value);
					valueFloat = Abs(value);

					sprintf(optionStr[i], "%s |e%.0f %s", TEXTPTR(temp), valueFloat, TEXTPTR(temp + 1));

					//sprintf(optionStr[i], "%s |e%d% %s", TEXTPTR(temp), valueInt, TEXTPTR(temp + 1));
					//sprintf(optionStr[i], TEXTPTR(temp), Abs(ao[idx].ps[optionInfo[i * 2]]));
					break;
				}
				*/
				sprintf(optionStr[i], TEXTPTR(TEXT_PREFIX_DESC + *ucPtr), value);
				isT += 13;
			}
		}

		for (i = 0; i < 6; i++) {
			if (gem[i]) {
				switch (i) {
				case ITEM_GEM_RUBY:
					temp = PREFIX_FIRE_REGIST;
					break;
				case ITEM_GEM_SAPPHIRE:
					temp = PREFIX_FROST_REGIST;
					break;
				case ITEM_GEM_AMETHYST:
					temp = PREFIX_THUNDER_REGIST;
					break;
				case ITEM_GEM_DIAMOND:
					temp = PREFIX_HOLY_REGIST;
					break;
				case ITEM_GEM_PERL:
					temp = PREFIX_DARK_REGIST;
					break;
				case ITEM_GEM_EMERALD:
					temp = SUFFIX_ARMOR;
					gem[i] *= 2;
					break;
				}

				sprintf(gemStr[i], TEXTPTR(TEXT_PREFIX_DESC + temp), gem[i]);
				isT += 13;
			}
		}

#ifdef SETITEM
		//��Ʈ ȿ�� �ɼ� �ؽ�Ʈ ����
		if (it->grade == GRADE_SET) {
			ucPtr = &setOption[(it->set % 100) * SETOPTIONDATASIZE];
			memset(setStr, 0, sizeof(setStr));

			//세트 이름 및 세트 개수
			sprintf(setStr[0], "|q%s|h(%d/%d)", TEXTPTR(TEXT_SETNAME_START + (it->set % 100)), ao[PLAYER].setCount[itemEquipSlot[it->type]], *(ucPtr + 15));
			isT += 20;

			//��Ʈ �ɼ�
			for (i = 1; i < 7 && *(ucPtr + 1) < EMPTY; i++, ucPtr += 3) {
				sprintf(setStr[i], TEXTPTR(TEXT_PREFIX_DESC + *(ucPtr + 1)), *(ucPtr + 2));
				sprintf(setStr[i], "%s|k(%dp)", setStr[i], *ucPtr);
				isT += 13;
			}
		}
#endif
	}
}

void SetNetString(ITEM* it)
{
	memset(skillStr, 0, sizeof(skillStr));

	if (menuFocus >= 100)
		sprintf(skillStr, textId[TEXT_PRICE_GOLD], it->gold * GOLDRATIO);
}

void SetActiveSkillBodyString(int index)
{
	const signed int* skPtr2 = &skillData[SKILLDATASIZE * index];
	int skillValue, i, skillLv, skillLv2;
	char* strPtr;
	int seconds = BUFFINITSECONDS;

	//문자열 합성

	skillLv = ao[raidPlayer].skillLv[index];
	skillLv2 = GetSkillLv(raidPlayer, index);
	skillValue = Max(-1, skillLv2 - 2);

	for (i = 0, strPtr = &skillBodyStr[0]; i < 2; i++, skillValue++, strPtr = &tempStr2[0]) {
		memset(strPtr, 0, 256);

		if (skillValue == MAXSKILLLV || (skillValue < 0 && index != SKILL_DIANA1 && index != SKILL_MAXX2))
			continue;

		//초기화
		memset(tempStr, 0, sizeof(tempStr));

		if (*skPtr2 == PASSIVE) {
			//패시브라면 : 기본적으로 능력치 하나만을 합성한다.
			if (skillValue < 0) {
				if (index == SKILL_DIANA1)
					temp = TEXT_GUN0;
				else
					temp = TEXT_BOOMERANG0;

				sprintf(strPtr, "%s", TEXTPTR(temp));
			}
			else {
				if (index == SKILL_ROBIN2)
					sprintf(strPtr, TEXTPTR(TEXT_SKILLEFFECTDESC_COMMON_ROBIN1 + index), *(skPtr2 + 6 + skillValue), GetSkillLv(PLAYER, index) == 0 ? 20 : GetSkillValue(PLAYER, index + 1));
				else if (index == SKILL_MAXX2)
					sprintf(strPtr, TEXTPTR(TEXT_SKILLEFFECTDESC_COMMON_ROBIN1 + index), *(skPtr2 + 6 + skillValue), skillLv2 / 2 + 1);
				else
					sprintf(strPtr, TEXTPTR(TEXT_SKILLEFFECTDESC_COMMON_ROBIN1 + index), *(skPtr2 + 6 + skillValue));
			}
		}
		else {
			//액티브라면
			switch (index) {
			default:
				//case SKILL_ROBIN6:		//�Ʒ��������� ���� ���� ����ø���?���? %s
				//case SKILL_ROBIN7:		//��ī�ο� ���� ����?���� �����Ѵ�. %s
				//case SKILL_ROBIN8:		//���η� ���� �ֵѷ� ������ ���� ���� ���ÿ� �����Ѵ�. %s
				//case SKILL_ROBIN9:		//몸통박치기로 적을 뒤로 날려버린다. %s
				//case SKILL_ROBIN10:	//Į������ ������ ���� ������Ų��. %s
				//case SKILL_ROBIN11:	//검을 회전시키며 찌르는 강력한 찌르기. %s
				//case SKILL_ROBIN12:	//������ ���Ӱ����� ���ϴ� ���ʻ��? %s
				//case SKILL_DIANA6:		//3방향으로 동시에 총을 발사한다. %s
				//case SKILL_DIANA7:		//������ ���� �ݻ�Ǵ�?�������� �߻��Ѵ�. %s
				//case SKILL_DIANA8:		//������ ȭ���� ����Ͽ�?���� ��Ÿ�Ѵ�. %s
				//case SKILL_DIANA9:		//���̳� ���� �����ϸ� �����ϴ� ����ź�� �߻��Ѵ�. %s
				//case SKILL_DIANA10:	//적을 추적하는 유도미사일을 발사한다. %s
				//case SKILL_DIANA11:	//총을 난사하여 주위의 적을 공격하는 초필살기. %s
				//case SKILL_DIANA12:	//적을 조준한 뒤 위성레이저가 발사된다. %s
				//case SKILL_MAXX7:		//���������?������ ���� �����ϸ�, �θ޶��� ��� �����?�����ϴ�. %s
				//case SKILL_MAXX8:		//사정거리가 짧고 관통력이 좋은 투척기술. %s
				//case SKILL_MAXX9:		//위쪽의 적을 공격하는 투척기술. %s
				//case SKILL_MAXX10:		//날아간 부메랑이 앞에서 머물며 회전한다. %s
				//case SKILL_MAXX11:		//�θ޶��� ���� �����?���� �����Ͽ� ������ �� ���ƿ´�. %s
				//case SKILL_MAXX12:		//던져진 부메랑이 주위의 적을 모두 공격하는 투척기술. %s
				//case SKILL_MAXX13:		//������ ������ �ְ��� ������ ���� �����ϴ� ���ʻ��? %s
				/*
				//공격스킬류
					//(���� ���ð�:|j%d��|b)
				//sprintf(strPtr, TEXTPTR(TEXT_SKILL_ETC2), RoundDiv(*(skPtr2 + 2) * (100 - (drawHandle == MD_GAMEMENU ? ao[PLAYER].ps[PS_DELAY] : 0)), 1200));

				//MP를 |i%d%%|b만큼 소비한다. %s
				//sprintf(strPtr, TEXTPTR(TEXT_SKILL_ETC1), RoundDiv(*(skPtr2 + 1) * (100 + 20 * skillValue), 100), tempStr);
				//memset(tempStr, 0, sizeof(tempStr));

				//기본 공격력의 |r%d%%|b의 위력을 지니며, %s
				//sprintf(tempStr, TEXTPTR(TEXT_SKILL_ETC0), RoundDiv(skillDescMod[pObj->type * 8 + (index % 30) - SKILL_ROBIN6] * (100 + *(skPtr2 + 6 + skillValue)), 10), strPtr);
				sprintf(tempStr, TEXTPTR(TEXT_SKILLDESC_ETC0), RoundDiv(skillDescMod[ao[PLAYER].type * 8 + (index % 30) - SKILL_ROBIN6] * (100 + *(skPtr2 + 6 + skillValue)), 10));
				//sprintf(tempStr, "%s", strPtr);

				strPtr[0] = '\0';

				//메인 설명
				sprintf(strPtr, TEXTPTR(TEXT_SKILLEFFECTDESC_COMMON_ROBIN1 + index), tempStr);
				*/
				sprintf(strPtr, "%s %s |r%d%%|b%s", TEXTPTR(TEXT_SKILLDESC_COMMON_ROBIN1 + index), TEXTPTR(TEXT_SKILL_DEFAULTATK), (int)RoundDiv(skillDescMod[ao[raidPlayer].type * 8 + (index % 30) - SKILL_ROBIN6] * (100 + *(skPtr2 + 6 + skillValue)), 10), TEXTPTR(TEXT_SKILL_POWER));
				break;
			case SKILL_ROBIN13:	//VIT가 |r%d%%|b만큼 증가한다. %s
			case SKILL_ROBIN14:	//�޴� �������� |i%d%%|b�� �ش��ϴ� MP�� �Ҹ��Ͽ� ���ظ� |r%d%%|b��ŭ ���ҽ�Ų��. %s
			case SKILL_ROBIN15:	//������ �ִ� �������� |r%d%%|b��ŭ ������ŵ�ϴ�. %s//ȸ�� ������ �ִ� HP�� |r%d%%|b��ŭ HP�� ȸ���Ѵ�. %s
			case SKILL_ROBIN16:	//최대 HP의 |i%d%%|b만큼 HP를 회복합니다. %s
			case SKILL_ROBIN17:	//���ظ� ���� �� ���� �������� |r%d%%|b�� ������ �ݻ��Ѵ�. %s
			case SKILL_DIANA14:	//방어력의 |r%d%%|b를 희생하면서 공격력을 |r%d%%|b만큼 증가시킨다. %s
			case SKILL_DIANA15:	//������ ���� �������� |i%d%%|b��ŭ MP�� ȸ���Ѵ�. %s
			case SKILL_DIANA16:	//크리티컬 성공률이 |r%d%%|b만큼 증가한다. %s
			case SKILL_MAXX14:	//������ ���� �������� |r%d%%|b��ŭ HP�� ȸ���Ѵ�. %s
			case SKILL_MAXX15:	//회피 성공률이 |r%d%%|b만큼 상승한다. %s
			case SKILL_MAXX17:	//기절 공격 성공률이 |r%d%%|b만큼 증가한다. %s
				/*
								//(���� ���ð�:|j%d��|b)
				//sprintf(strPtr, TEXTPTR(TEXT_SKILL_ETC2), RoundDiv(*(skPtr2 + 2) * (100 - (drawHandle == MD_GAMEMENU ? ao[PLAYER].ps[PS_DELAY] : 0)), 1200));

				//MP를 |i%d%%|b만큼 소비한다. %s
				//sprintf(strPtr, TEXTPTR(TEXT_SKILL_ETC1), RoundDiv(*(skPtr2 + 1) * (100 + 20 * skillValue), 100), tempStr);
				//memset(tempStr, 0, sizeof(tempStr));

				//메인 설명
				//if (index == SKILL_ROBIN14)
				//	sprintf(tempStr, TEXTPTR(TEXT_SKILLEFFECTDESC_COMMON_ROBIN1 + index), barrierEtcData[skillValue], *(skPtr2 + 6 + skillValue), strPtr);
				//else if (index == SKILL_DIANA14)
				//	sprintf(tempStr, TEXTPTR(TEXT_SKILLEFFECTDESC_COMMON_ROBIN1 + index), berserkEtcData[skillValue], *(skPtr2 + 6 + skillValue), strPtr);
				//else
					sprintf(tempStr, TEXTPTR(TEXT_SKILLEFFECTDESC_COMMON_ROBIN1 + index), *(skPtr2 + 6 + skillValue), strPtr);

				strPtr[0] = '\0';

				//|e%d%%�� |b���� %s
				sprintf(strPtr, TEXTPTR(TEXT_SKILL_ETC3), 30, tempStr);
				*/
				strPtr[0] = '\0';
#ifdef SKILL_MAXX14_TO_SKILL_MAXX1
				if (index == SKILL_MAXX14)
					seconds += *(skPtr2 + 6 + skillValue) / FPS;
#endif
				//|e%d%%�� |b���� %s
				switch (index) {
				case SKILL_ROBIN13:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_ROBIN13_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_ROBIN13_SEP2));
					break;
				case SKILL_ROBIN14:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_ROBIN14_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_ROBIN14_SEP2));
					break;
				case SKILL_ROBIN15:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_ROBIN15_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_ROBIN15_SEP2));
					break;
				case SKILL_ROBIN16:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_ROBIN16_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_ROBIN16_SEP2));
					break;
				case SKILL_ROBIN17:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_ROBIN17_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_ROBIN17_SEP2));
					break;

				case SKILL_DIANA14:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_DIANA14_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_DIANA14_SEP2));
					break;
				case SKILL_DIANA15:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_DIANA15_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_DIANA15_SEP2));
					break;
				case SKILL_DIANA16:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_DIANA16_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_DIANA16_SEP2));
					break;

				case SKILL_MAXX14:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_MAXX14_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_MAXX14_SEP2));
					break;
				case SKILL_MAXX15:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_MAXX15_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_MAXX15_SEP2));
					break;
				case SKILL_MAXX17:
					sprintf(strPtr, "|e%d%s %s |r%d%%|b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_MAXX17_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_MAXX17_SEP2));
					break;
				}
				break;
			case SKILL_DIANA13:	//회복탄을 발사하여 최대 HP의 |r%d%%|b만큼 HP를 회복한다. %s
				/*
				//(���� ���ð�:|j%d��|b)
				//sprintf(tempStr, TEXTPTR(TEXT_SKILL_ETC2), RoundDiv(*(skPtr2 + 2) * (100 - (drawHandle == MD_GAMEMENU ? ao[PLAYER].ps[PS_DELAY] : 0)), 1200));

				//MP를 |i%d%%|b만큼 소비한다. %s
				//sprintf(tempStr, TEXTPTR(TEXT_SKILL_ETC1), RoundDiv(*(skPtr2 + 1) * (100 + 20 * skillValue), 100), strPtr);
				strPtr[0] = '\0';

				//메인 설명
				sprintf(strPtr, TEXTPTR(TEXT_SKILLEFFECTDESC_COMMON_ROBIN1 + index), *(skPtr2 + 6 + skillValue), tempStr);
				*/
				sprintf(strPtr, "|e%s |r%d%%|b%s", TEXTPTR(TEXT_SKILL_DIANA13_SEP1), (int)*(skPtr2 + 6 + skillValue), TEXTPTR(TEXT_SKILL_DIANA13_SEP2));

				break;
			case SKILL_DIANA17:	//적의 방어도를 |r%d%%|b만큼 무시하여 추가피해를 입힌다. %s
				/*
				//공격스킬류
				//(���� ���ð�:|j%d��|b)
				sprintf(tempStr, TEXTPTR(TEXT_SKILL_ETC2), RoundDiv(*(skPtr2 + 2) * (100 - (drawHandle == MD_GAMEMENU ? ao[raidPlayer].ps[PS_DELAY] : 0)), FPS * 100));

				//메인 설명
				sprintf(strPtr, TEXTPTR(TEXT_SKILLDESC_COMMON_ROBIN1 + index), 10 + *(skPtr2 + 6 + skillValue) / FPS, tempStr);
				*/
				seconds = ao[raidPlayer].buff[INC_IGNORE];
				sprintf(strPtr, "|e%d%s %s |b%s", (int)seconds, TEXTPTR(TEXT_SKILL_SECONDS_WHILE), TEXTPTR(TEXT_SKILL_DIANA17_SEP1), TEXTPTR(TEXT_SKILL_DIANA17_SEP2));
				break;
			case SKILL_MAXX16:	//ȸ�� ������ |i%d|b��ŭ MP�� ȸ���Ѵ�. %s
				/*
				//공격스킬류
				//(���� ���ð�:|j%d��|b)
				sprintf(tempStr, TEXTPTR(TEXT_SKILL_ETC2), RoundDiv(*(skPtr2 + 2) * (100 - (drawHandle == MD_GAMEMENU ? ao[raidPlayer].ps[PS_DELAY] : 0)), FPS * 100) + (*(skPtr2 + 6 + skillValue) / FPS));

				//메인 설명
				sprintf(strPtr, TEXTPTR(TEXT_SKILLDESC_COMMON_ROBIN1 + index), tempStr);
				*/
				sprintf(strPtr, "|b%s %s%d%s", TEXTPTR(TEXT_SKILL_DIANA16_SEP1), TEXTPTR(TEXT_SKILL_COOLTIME), (int)RoundDiv(*(skPtr2 + 2) * (100 - (drawHandle == MD_GAMEMENU ? ao[raidPlayer].ps[PS_DELAY] : 0)), FPS * 100), TEXTPTR(TEXT_SKILL_SECONDS));
				break;
			}
		}
	}

	memcpy(skillBodyStr, strPtr, sizeof(skillBodyStr));
	isT = (LineTextStr(skillBodyStr, 1000, 1000, 144 * _2X - 8 * _2X - 2 * _2X, -1, -1, 1.0f)) * 13 * _2X + 24 * _2X + 8 * _2X;
}

void SetNpcEquip(ITEM* it)
{
	int i;
	int equipItem = itemEquipSlot[it->type];

	for (i = 1; i < 3; i++) {
		//memcpy(optionStr[11], equipImg, TOTALEQUIP);

		//if (ao[i].equipImg[equipItem])
		//	ao[i].equipImg[equipItem] = ((ao[i].equipImg[equipItem] - 1) % 8 + ao[PLAYER + i].type * 8) + 1;
		//else
		//	ao[i].equipImg[equipItem] = 0;
		if (ao[i].equip[equipItem].type != EMPTY)
			ao[i].equipImg[equipItem] = it->detail + 1;
		else
			ao[i].equipImg[equipItem] = 0;

		//LoadImg(ROBIN_PART_IMG + ao[PLAYER + i].type * ROBIN_IMG_CNT + equipItem);
		//memcpy(equipImg, optionStr[11], TOTALEQUIP);
	}
}

void SetNpcEquipDetail(int npc, int slot, int itemType, int itemDetail, int itemGrade)
{
	ao[npc].equip[slot].type = itemType;
	ao[npc].equip[slot].detail = itemDetail;
	ao[npc].equip[slot].grade = itemGrade;
	ao[npc].equipImg[slot] = itemDetail + 1;

}

void ResurrectionEffect(OBJECT* pObj)
{
	if (pObj->moveHandler == CUTOFFMOVE)
		return;

	pObj->levelUpFrame = 1;
	pObj->invincible = FPS;
	pObj->hp = pObj->ps[PS_HP];
	pObj->mp = pObj->ps[PS_MP];
	memset(pObj->debuf, 0, sizeof(pObj->debuf));
	pObj->dead = false;
	pObj->O2 = OXYGEN;
}

#include "HeroFragmentsReview.inc"
