#include "DrawCallBack.h"
#include "DrawEng.h"
#include "proc_help.h"
#include "apexUtils.h"
#include "imgui/imgui.h"
#include "DriverHelp.h"
#include <cstdlib>
#include <sstream>
#include <string>
#include <iostream>

void drawMenu();
void drawEntity();
using namespace std;
std::vector<ImVec2> itemLocals;
char* entityData = 0;
bool playerDataInit = false;
char* renderBuff = 0;
INT64 lastTime = 0;

void draw() {
	if (!playerDataInit)
	{
		entityData = (char*)malloc(m_bleedoutState + 800);
		renderBuff = (char*)malloc(512);
		playerDataInit = true;
		QueryPerformanceCounter((LARGE_INTEGER*)&lastTime);
	}
	drawMenu();
	drawEntity();
}

void glow2(uint64_t addr, float r, float g, float b) {
	uint32_t pid = (uint32_t)gamePID;
	Write(pid, addr + 0x03C8, true);
	Write(pid, addr + 0x440, 1);
	Write(pid, addr + 0x1D0, r);
	Write(pid, addr + 0x1D0 + 0x4, g);
	Write(pid, addr + 0x1D0 + 0x8, b);
	//for (int offset = 0x2F8; offset <= 0x328; offset += 0x4)
	for (int offset = 0x388; offset <= 0x3AC; offset += 0x4)
		Write(pid, addr + offset, FLT_MAX);
	Write(pid, addr + 0x394, FLT_MAX);
}

void drawEntity() {
	itemLocals.clear();
	readWorldArray(&worldArray);
	ImDrawList* drawList = ImGui::GetForegroundDrawList();
	int _50Players = 0;
	for (ApexEntity entity : apexEntityList) {
		if (appConfigs.PeiJianTouShi && (entity.flag >= 62 || entity.flag == 38 || entity.flag == 25 || entity.flag == 28)) continue;
		readMem(gamePID, entity.point, m_bleedoutState + 8, entityData);
		Vec3D entityLocal = *(Vec3D*)&entityData[m_vecAbsOrigin];
		float ViewW = worldArray[3][0] * entityLocal.x + worldArray[3][1] * entityLocal.y + worldArray[3][2] * entityLocal.z + worldArray[3][3];
		if (entity.type == 1) {
			float BoxX = gamePoint.x + CentWindow.x + (worldArray[0][0] * entityLocal.x + worldArray[0][1] * entityLocal.y +
				worldArray[0][2] * entityLocal.z + worldArray[0][3]) * ViewW * CentWindow.x;
			float BoxY1 = gamePoint.y + CentWindow.y - (worldArray[1][0] * entityLocal.x + worldArray[1][1] * entityLocal.y +
				worldArray[1][2] * (entityLocal.z + 70) + worldArray[1][3]) * ViewW * CentWindow.y;
			float BoxY = gamePoint.y + CentWindow.y - (worldArray[1][0] * entityLocal.x + worldArray[1][1] * entityLocal.y +
				worldArray[1][2] * (entityLocal.z - 10) + worldArray[1][3]) * ViewW * CentWindow.y;
			if (BoxX - (BoxY1 - BoxY) / 4 > windowW || BoxX - (BoxY1 - BoxY) / 4 < -70 || BoxY1 > windowH || BoxY1 < 0) continue;
			int status = *(int*)&entityData[m_bleedoutState];
			if (status == 0 && (int)entity.distance <= 50) {
				int blood = *(int*)&entityData[m_iHealth];
				int armor = *(int*)&entityData[m_shieldHealthMax - 4];
				if (blood <= 0 || blood > 100 || (blood == 50 && armor == 0)) continue;
				_50Players++;
			}
			ImColor playerColor;
			if (status != 0) {
				playerColor = ImColor({ 0, 120, 255 });
				glow2(entity.point, 0.f, 5.f, 5.f);
			}
			else {
				playerColor = ImColor({ 255, 80, 80 });
				glow2(entity.point, 0.f, 15.f, 0.f);
			}
			int blood = *(int*)&entityData[m_iHealth];
			int armor = *(int*)&entityData[m_shieldHealthMax - 4];
			if (blood <= 0 || blood > 100 || (blood == 50 && armor == 0)) continue;
			if (appConfigs.FangKuang) {
				const char* fNormal = StrA(u8"%s\n%d\0");
				sprintf(renderBuff, fNormal, entity.WeaponName, entity.zc);
				drawStrockText(drawList, font, 12, { (BoxX - (BoxY1 - BoxY) / 4) + (BoxY1 - BoxY) / 2, BoxY }, playerColor, renderBuff);
				if (entity.distance < appConfigs.TouShiFanWei && appConfigs.GuGeTouShi) {
					DrawBone(drawList, entity.point, entityLocal, font, myFontSize, ImColor({ 0, 255, 255 }));
				}
			}
		}
		if (ViewW < 0.01) {
			continue;
		}
		ViewW = 1 / ViewW;
		if (entity.type == 0) {
			if (entity.distance > 50.f)continue;
			float BoxX = gamePoint.x + CentWindow.x + (worldArray[0][0] * entityLocal.x + worldArray[0][1] * entityLocal.y +
				worldArray[0][2] * entityLocal.z + worldArray[0][3]) * ViewW * CentWindow.x;
			float BoxY = gamePoint.y + CentWindow.y - (worldArray[1][0] * entityLocal.x + worldArray[1][1] * entityLocal.y +
				worldArray[1][2] * entityLocal.z + worldArray[1][3]) * ViewW * CentWindow.y;
			if (BoxX > windowW || BoxX < -70 || BoxY > windowH || BoxY < 0) {
				continue;
			}
			const char* fNormal = "%s %d\0";//%s| %d|
			sprintf(renderBuff, fNormal, entity.apexName, entity.distance);// entity.name, entity.distance,entity.flagentity.apexName ,
		startFor:
			for (ImVec2 local : itemLocals) {
				if (local.x == BoxX && local.y == BoxY) {
					BoxY -= 17;
					goto startFor;
				}
			}
			itemLocals.emplace_back(BoxX, BoxY);
			drawStrockText(drawList, font, myFontSize, { BoxX, BoxY }, entity.color, renderBuff);
		}
		else if (entity.type == 2) {			
			char* name = (char*)u8"npc";
			float BoxX = gamePoint.x + CentWindow.x + (worldArray[0][0] * entityLocal.x + worldArray[0][1] * entityLocal.y +
				worldArray[0][2] * entityLocal.z + worldArray[0][3]) * ViewW * CentWindow.x;
			float BoxY = gamePoint.y + CentWindow.y - (worldArray[1][0] * entityLocal.x + worldArray[1][1] * entityLocal.y +
				worldArray[1][2] * entityLocal.z + worldArray[1][3]) * ViewW * CentWindow.y;
			if (BoxX > windowW || BoxX < -70 || BoxY > windowH || BoxY < 0) {
				continue;
			}
			const char* fNormal = "%s %d\0";//| %d
			sprintf(renderBuff, fNormal, name, entity.distance);//, entity.distance
			itemLocals.emplace_back(BoxX, BoxY);
			drawStrockText(drawList, font, myFontSize, { BoxX, BoxY }, entity.color, renderBuff);
		}
		else if (entity.type == 3) {
			char* name = (char*)u8"GAS";//뗀폭틸
			float BoxX = gamePoint.x + CentWindow.x + (worldArray[0][0] * entityLocal.x + worldArray[0][1] * entityLocal.y +
				worldArray[0][2] * entityLocal.z + worldArray[0][3]) * ViewW * CentWindow.x;
			float BoxY = gamePoint.y + CentWindow.y - (worldArray[1][0] * entityLocal.x + worldArray[1][1] * entityLocal.y +
				worldArray[1][2] * entityLocal.z + worldArray[1][3]) * ViewW * CentWindow.y;
			if (BoxX > windowW || BoxX < -70 || BoxY > windowH || BoxY < 0) {
				continue;
			}
			const char* fNormal = "%s\0";//| %d
			sprintf(renderBuff, fNormal, name);//, entity.distance
			itemLocals.emplace_back(BoxX, BoxY);
			drawStrockText(drawList, font, myFontSize, { BoxX, BoxY }, entity.color, renderBuff);
		}
		else if (entity.type == 4) {
			char* name = (char*)u8"ve";//潼야
			float BoxX = gamePoint.x + CentWindow.x + (worldArray[0][0] * entityLocal.x + worldArray[0][1] * entityLocal.y +
				worldArray[0][2] * entityLocal.z + worldArray[0][3]) * ViewW * CentWindow.x;
			float BoxY = gamePoint.y + CentWindow.y - (worldArray[1][0] * entityLocal.x + worldArray[1][1] * entityLocal.y +
				worldArray[1][2] * entityLocal.z + worldArray[1][3]) * ViewW * CentWindow.y;
			if (BoxX > windowW || BoxX < -70 || BoxY > windowH || BoxY < 0) {
				continue;
			}
			const char* fNormal = "%s %d\0";//| %d
			sprintf(renderBuff, fNormal, name, entity.distance);//, entity.distance
			itemLocals.emplace_back(BoxX, BoxY);
			drawStrockText(drawList, font, myFontSize, { BoxX, BoxY }, entity.color, renderBuff);
		}
		else if (entity.type == 5) {
			char* name = (char*)u8"dloot";//潼야
			float BoxX = gamePoint.x + CentWindow.x + (worldArray[0][0] * entityLocal.x + worldArray[0][1] * entityLocal.y +
				worldArray[0][2] * entityLocal.z + worldArray[0][3]) * ViewW * CentWindow.x;
			float BoxY = gamePoint.y + CentWindow.y - (worldArray[1][0] * entityLocal.x + worldArray[1][1] * entityLocal.y +
				worldArray[1][2] * entityLocal.z + worldArray[1][3]) * ViewW * CentWindow.y;
			if (BoxX > windowW || BoxX < -70 || BoxY > windowH || BoxY < 0) {
				continue;
			}
			const char* fNormal = "%s %d\0";//| %d
			sprintf(renderBuff, fNormal, name, entity.distance);//, entity.distance
			itemLocals.emplace_back(BoxX, BoxY);
			drawStrockText(drawList, font, myFontSize, { BoxX, BoxY }, entity.color, renderBuff);
		}
	}
	sprintf(renderBuff, StrA(u8"50M Lives: %d\0"), _50Players);
	drawStrockText(drawList, font, 22, { (float)CentWindow.x - 100, 30.f }, _50Players == 0 ? ImColor{ 0, 255, 255 } : ImColor{ 255, 0, 0 }, renderBuff);
}

void drawMenu() {
	if (!appConfigs.MenuStatus) {
		return;
	}
	INT64 nowTime = 0;
	QueryPerformanceCounter((LARGE_INTEGER*)&nowTime);
	ImDrawList* drawList = ImGui::GetForegroundDrawList();
	const char* fps = StrA(u8"Framet: %lld ms / Fps: %.1f\0");
	INT64 usedTime = (nowTime - lastTime) / 10000;
	sprintf(renderBuff, fps, usedTime, usedTime == 0 ? 9999.f : (float)(1000.f / usedTime));
	lastTime = nowTime;
	drawStrockText(drawList, font, 16, { 10, 10 }, ImColor(0, 255, 255), renderBuff);

	int menuTop = 50;// (gameRect.bottom - 1000) / 3;
	int menuIndex = 0;
	drawStrockText(drawList, font, myFontSize, { 10, (float)menuTop }, { 0, 255, 255 }, StrA(u8"CatApex C++ [Home]Hide/Show"));

	++menuIndex;
	drawStrockText(drawList, font, myFontSize, { 10, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.FangKuang ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, StrA(u8"ESP[F11]"));
	drawStrockText(drawList, font, myFontSize, { 123, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.FangKuang ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, appConfigs.FangKuang ? StrA(u8"ON") : StrA(u8"OFF"));

	++menuIndex;
	drawStrockText(drawList, font, myFontSize, { 10, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.GuGeTouShi ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, StrA(u8"DrawBone[F10]"));
	drawStrockText(drawList, font, myFontSize, { 123, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.GuGeTouShi ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, appConfigs.GuGeTouShi ? StrA(u8"ON") : StrA(u8"OFF"));

	++menuIndex;
	drawStrockText(drawList, font, myFontSize, { 10, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.FangKuang ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, StrA(u8"WallHack dis[F2]"));
	drawStrockText(drawList, font, myFontSize, { 123, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.FangKuang ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, to_string((int)appConfigs.TouShiFanWei).c_str());

	++menuIndex;
	drawStrockText(drawList, font, myFontSize, { 10, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.WuPingTouShi ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, StrA(u8"Item Draw[F3]"));
	drawStrockText(drawList, font, myFontSize, { 123, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.WuPingTouShi ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, appConfigs.WuPingTouShi ? StrA(u8"ON") : StrA(u8"OFF"));

	++menuIndex;
	drawStrockText(drawList, font, myFontSize, { 10, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.WuPingTouShi ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, StrA(u8"Item range[F4]"));
	drawStrockText(drawList, font, myFontSize, { 123, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.WuPingTouShi ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, to_string((int)appConfigs.WuPingFanWei).c_str());

	++menuIndex;
	drawStrockText(drawList, font, myFontSize, { 10, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.PeiJianTouShi ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, StrA(u8"Hide Mice[F5]"));
	drawStrockText(drawList, font, myFontSize, { 123, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.PeiJianTouShi ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, appConfigs.PeiJianTouShi ? StrA(u8"ON") : StrA(u8"OFF"));

	++menuIndex;
	drawStrockText(drawList, font, myFontSize, { 10, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.RecoilControl ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, StrA(u8"Recoil Control[F6]"));
	drawStrockText(drawList, font, myFontSize, { 123, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.RecoilControl ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, appConfigs.RecoilControl ? StrA(u8"ON") : StrA(u8"OFF"));

	++menuIndex;
	drawStrockText(drawList, font, myFontSize, { 10, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.XianShiZhaZhu ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, StrA(u8"Show gender[F7]"));
	drawStrockText(drawList, font, myFontSize, { 123, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.XianShiZhaZhu ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, appConfigs.XianShiZhaZhu ? StrA(u8"ON") : StrA(u8"OFF"));

	++menuIndex;
	drawStrockText(drawList, font, myFontSize, { 10, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.KaiFaZheXuanXiang ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, StrA(u8"Developer[F12]"));
	drawStrockText(drawList, font, myFontSize, { 123, (float)menuTop + (menuIndex + 1) * 20 - 2 },
		appConfigs.KaiFaZheXuanXiang ? ImColor{ 0, 255, 255 } : ImColor{ 255, 255, 255 }, appConfigs.KaiFaZheXuanXiang ? StrA(u8"ON") : StrA(u8"OFF"));
}