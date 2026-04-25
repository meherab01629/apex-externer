#include <Windows.h>
#include "proc_help.h"
#include "hackerThreads.h"
#include "DriverHelp.h"
#include "apexUtils.h"
#include <vector>
#include <cmath>
#include "DrawEng.h"

using namespace std;

POINT gamePoint = {};
RECT gameRect = {};
__int64 TempPoint = 0;
__int64 ArrayPoint = 0;
__int64 MySelfPoint = 0;
__int64 EntityListPoint = 0;
float worldArray[4][4] = {
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		{0, 0, 0, 0}
};
int MyTeam;
__int64 _VIEWANGLE = 0;
std::vector<ApexEntity> apexEntityList;
int windowW;
int windowH;
POINT CentWindow;

/*信息线程*/
DWORD WINAPI InfoThread(LPVOID lpParam) {
	int a = false;
	CentWindow = { 0, 0 };
	while (!a) {
		DWORD gameID = GetProcessIDByName("r5apex.exe");
		if (gameID == 0) exit(0);
		POINT tempGamePoint = {};
		RECT tempGameRect = {};
		ClientToScreen(hGameWind, &tempGamePoint);//获取游戏窗口值写入tempgamepoint的地址  是把窗口坐标转换为屏幕坐标
		GetClientRect(hGameWind, &tempGameRect);//获取窗口大小
		if (tempGamePoint.x != gamePoint.x || tempGamePoint.y != gamePoint.y || tempGameRect.right != gameRect.right || tempGameRect.bottom != gameRect.bottom)
		{
			MoveWindow(myHWND, tempGamePoint.x, tempGamePoint.y, tempGameRect.right, tempGameRect.bottom, true);
			printf(StrA("Checked the game window moved. ReDraw\n"));
		}
		gamePoint = tempGamePoint;
		gameRect = tempGameRect;
		windowW = gameRect.right;//获取游戏宽度
		windowH = gameRect.bottom;//获取游戏高度
		CentWindow.x = windowW / 2;//获取游戏中心的点
		CentWindow.y = windowH / 2;

		readMem(gamePID, hGameModule + OFFSET_ViewRender, 8, &TempPoint);
		readMem(gamePID, TempPoint + OFFSET_ViewMatrix, 8, &ArrayPoint);//获取矩阵信息
		readMem(gamePID, hGameModule + LocalPlayer, 8, &MySelfPoint);//获取我的信息的地址
		readMem(gamePID, MySelfPoint + m_iTeamNum, 4, &MyTeam);//获取我的队伍的号码
		_VIEWANGLE = MySelfPoint + OFFSET_VIEWANGLE;
		Sleep(1000);
	}
	return 0;
}
/*实物处理线程*/
DWORD WINAPI EntityManager(LPVOID lpParam) {
	initEntityNames();//初始化实物的id对应名称，分配内存
	initBones();
	EntityListPoint = hGameModule + cl_entitylist;//游戏基址加玩家列表的地址偏移就是玩家列表现在的地址
	bool a = false;
	char* apexName = (char*)calloc(32, 32);
	__int64 cuPoint;
	int len = 65536 << 5;
	char* EntityListMem = (char*)malloc(len + 1);//实物列表的缓存
	char* EntityMemCached = (char*)malloc(0x10340);//单个实物信息的缓存
	char* prop_scriptBuff = (char*)malloc(512);
	char* weaponData = (char*)malloc(m_flProjectileSpeed + 16);
	char* weaponModelStr = (char*)malloc(50);
	char* entityInfoNameStr = (char*)malloc(80);

	char* mySelfData = (char*)malloc(0x44b8 + 160);
	while (!a) {
		Sleep(300);//300ms刷新时间
		readMem(gamePID, MySelfPoint, 0x44b8 + 160, mySelfData);
		vector<ApexEntity> tempEntityList;
		readMem(gamePID, EntityListPoint, len, EntityListMem);//读取实物列表
		Vec3D myLocal = {};
		readVec3D(MySelfPoint + m_vecAbsOrigin, &myLocal);
		//printf("myLocal.x:%f\n", myLocal.x);
		for (int i = 0; i < 65535; ++i) {
			cuPoint = *(__int64*)&EntityListMem[i << 5];//从实物列表中读取每个实物的地址,也就是i右移五位就是实物地址
			if (cuPoint < 1000000) continue;
			readMem(gamePID, cuPoint, 65537, EntityMemCached);//获取单个实物的信息
			__int64 apexNamePoint = 0;
			apexNamePoint = *(__int64*)&EntityMemCached[m_iSignifierName];//类型名 prop_survival的地址
			if (apexNamePoint < 1000000) continue;
			readMem(gamePID, apexNamePoint, 32, apexName);//从类型名地址中读取类型名
			if (appConfigs.KaiFaZheXuanXiang) {//ON发者
				int flag = *(int*)&EntityMemCached[m_customScriptInt];
				Vec3D local = *(Vec3D*)&EntityMemCached[m_vecAbsOrigin];
				//printf("local.x:%f\n",local.x);
				float xx = local.x - myLocal.x;
				float yy = local.y - myLocal.y;
				float zz = local.z - myLocal.z;
				float distance = sqrt(xx * xx + yy * yy + zz * zz);
				distance *= 0.01905f;
				char* ModelName = (char*)malloc(80);
				GetEntityTypeStr(cuPoint, ModelName);
				char* apexName1 = (char*)calloc(32, 32);
				readMem(gamePID, apexNamePoint, 32, apexName1);
				ApexEntity entity = { cuPoint, 0, flag, ModelName, apexName1, ImColor(0, 255, 255), i, distance, {},"" };
				tempEntityList.emplace_back(entity);
				//printf("apexName: %s  ModelName: %s distance:%d\n",apexName, ModelName, distance);
				continue;
			}
			else if (!memcmp(apexName, "prop_survival", 14)) { //物品透视 type = 0
				Vec3D local = *(Vec3D*)&EntityMemCached[m_vecAbsOrigin];
				float xx = local.x - myLocal.x;
				float yy = local.y - myLocal.y;
				float zz = local.z - myLocal.z;
				float distance = sqrt(xx * xx + yy * yy + zz * zz);
				distance *= 0.01905f;
				if (distance > 350)continue;
				int flag = *(int*)&EntityMemCached[m_customScriptInt];
				//printf("flag: %d\n", flag);
				ItemInfo item = entityNames[flag];
				if (item.color == 0) continue;
				if (!appConfigs.WuPingTouShi) continue;
				if (distance > appConfigs.WuPingFanWei && (item.color != colors.ShiShi || distance > 350)) continue;
				if (item.color == colors.ShiShi) {
					item.color = ImColor(rand() % (255 - 1 + 1) + 1, rand() % (255 - 1 + 1) + 1, rand() % (255 - 1 + 1) + 1);
				}
				ApexEntity entity = { cuPoint, 0, flag, (char*)item.name, apexName, item.color, i, distance, item };//(char*)item.name+
				tempEntityList.emplace_back(entity);
				continue;
			}
			else if (!memcmp(apexName, "player", 7) || !memcmp(apexName, "npc_dummie", 10)) {//人物透视 type = 1
				Vec3D local = *(Vec3D*)&EntityMemCached[m_vecAbsOrigin];
				int team = *(int*)&EntityMemCached[m_iTeamNum];
				if (team == MyTeam) continue;
				if (cuPoint == MySelfPoint) continue;
				float xx = local.x - myLocal.x;
				float yy = local.y - myLocal.y;
				float zz = local.z - myLocal.z;
				float distance = sqrt(xx * xx + yy * yy + zz * zz);
				distance *= 0.01905f;
				if (distance > appConfigs.TouShiFanWei) continue;//透视范围
				int weaponEntityid = 0;
				__int64 weaponEntityPoint = 0;
				weaponEntityid = *(int*)&EntityMemCached[m_latestPrimaryWeapons];// +m_allWeapons];
				weaponEntityid &= 0xFFFF;
				//printf("weaponEntityid: %d\n", weaponEntityid);
				if (weaponEntityid > 0 && weaponEntityid < 65535) {
					readMem(gamePID, EntityListPoint + (weaponEntityid << 5), 8, &weaponEntityPoint);
				}
				readMem(gamePID, weaponEntityPoint, m_flProjectileSpeed + 32, weaponData);//读取武器信息缓存区
				GetEntityTypeStr(weaponEntityPoint, entityInfoNameStr);
				if (!memcmp("mdl/weapons/", entityInfoNameStr, 12)) {//在模型名称中提取武器名称
					char* newModelName = &entityInfoNameStr[12];
					for (size_t i = 0; i < 50; i++) {
						if (newModelName[i] == '/') {
							weaponModelStr[i] = '\0';
							break;
						}
						weaponModelStr[i] = newModelName[i];
					}
				}
				int myarmo = *(int*)&weaponData[m_ammoInClip];
				//printf("myarmo:%d\n", myarmo);
				float vis_t = *(float*)&EntityMemCached[lastVisibleTime]; //Read<float>((uintptr_t)gamePID, cuPoint + lastVisibleTime); //*(float*)&EntityMemCached[lastVisibleTime];
				//printf("visablet: %f\n", vis_t);
				ApexEntity entity = { cuPoint, 1, 0, NULL, apexName, 255, i, distance, {}, GetWeaponName(weaponModelStr), getNamePoint(i) ,myarmo, vis_t };//
				tempEntityList.emplace_back(entity);
				continue;
			}
			else if (!memcmp(apexName, "npc_frag", 8) || !memcmp(apexName, "npc_marvin", 10)) {//type = 2  npc就是Non-Player Character,也就是非玩家控制角色
				if (!appConfigs.XianShiZhaZhu) continue;
				int flag = *(int*)&EntityMemCached[m_customScriptInt];
				Vec3D local = *(Vec3D*)&EntityMemCached[m_vecAbsOrigin];
				float xx = local.x - myLocal.x;
				float yy = local.y - myLocal.y;
				float zz = local.z - myLocal.z;
				float distance = sqrt(xx * xx + yy * yy + zz * zz);
				distance *= 0.01905f;
				if (distance > 350)continue;
				ApexEntity entity = { cuPoint, 2, flag, NULL, apexName, ImColor(0, 255, 200), 0, distance, {} };
				tempEntityList.emplace_back(entity);
				continue;
			}
			else if (!memcmp(apexName, "prop_script", 12)) {//type = 3 grenade_frag
				int flag = *(int*)&EntityMemCached[m_customScriptInt];
				Vec3D local = *(Vec3D*)&EntityMemCached[m_vecAbsOrigin];
				float xx = local.x - myLocal.x;
				float yy = local.y - myLocal.y;
				float zz = local.z - myLocal.z;
				float distance = sqrt(xx * xx + yy * yy + zz * zz);
				distance *= 0.01905f;
				if (distance > 200)continue;
				GetEntityTypeStr(cuPoint, prop_scriptBuff);
				//printf("prop_scriptBuff: %s\n", prop_scriptBuff);
				if (memcmp(prop_scriptBuff, "mdl/props/caustic_gas_tank", 26)) continue; //毒气罐
				ApexEntity entity = { cuPoint, 3, flag, NULL, apexName, ImColor(255, 0, 0), 0, distance, {} };
				tempEntityList.emplace_back(entity);
				continue;
			}
			else if (!memcmp(apexName, "player_vehicle", 14)) {//type = 3  载具
				int flag = *(int*)&EntityMemCached[m_customScriptInt];
				Vec3D local = *(Vec3D*)&EntityMemCached[m_vecAbsOrigin];
				float xx = local.x - myLocal.x;
				float yy = local.y - myLocal.y;
				float zz = local.z - myLocal.z;
				float distance = sqrt(xx * xx + yy * yy + zz * zz);
				distance *= 0.01905f;
				if (distance > 350)continue;
				ApexEntity entity = { cuPoint, 4, flag, NULL, apexName, ImColor(0, 255, 255), 0, distance, {} };
				tempEntityList.emplace_back(entity);
				continue;
			}
			else if (!memcmp(apexName, "prop_dynamic", 12)) {
				int flag = *(int*)&EntityMemCached[m_customScriptInt];
				Vec3D local = *(Vec3D*)&EntityMemCached[m_vecAbsOrigin];
				float xx = local.x - myLocal.x;
				float yy = local.y - myLocal.y;
				float zz = local.z - myLocal.z;
				float distance = sqrt(xx * xx + yy * yy + zz * zz);
				distance *= 0.01905f;
				if (distance > 350)continue;
				GetEntityTypeStr(cuPoint, prop_scriptBuff);
				if (memcmp(prop_scriptBuff, "mdl/vehicle/drop_loot", 21))continue;
				ApexEntity entity = { cuPoint, 5, flag, NULL, apexName, ImColor(0, 255, 255), 0, distance, {} };
				tempEntityList.emplace_back(entity);
				continue;
			}
		}
		apexEntityList.clear();
		apexEntityList = tempEntityList;//同步实物信息
	}
	return 0;
}
DWORD WINAPI StartDraw(LPVOID lpParam) {
	try {
		gamePoint.x = 0;
		gamePoint.y = 0;
		gameRect.left = 0;
		gameRect.top = 0;
		gameRect.right = 0;
		gameRect.bottom = 0;
		ClientToScreen(hGameWind, &gamePoint);
		GetClientRect(hGameWind, &gameRect);
		startDraw();
		return 0;
	}
	catch (wchar_t* str) {
		MessageBoxW(NULL, str, L"Error", NULL);
	}
}
/*读取游戏文件*/
bool check_version() {
	// Sanity check the image base address...
	if (hGameModule == 0 || (hGameModule & 0xfff) != 0) {
		printf(StrA("apex(%u) Invalid image base: perhaps your bypass is incomplete.\n"), gamePID);
		return false;
	}
	IMAGE_DOS_HEADER dos_header;
	IMAGE_NT_HEADERS64 nt_headers;
	if (!(read(gamePID, hGameModule, dos_header) && read(gamePID, hGameModule + dos_header.e_lfanew, nt_headers))) {
		printf(StrA("apex(%u) Error reading headers: incorrect image base dos_header , broken bypass or other issue!\n"), gamePID);
		return false;
	}
	printf(StrA("\ndos_header:%p\nnt_headers:%p\n"), dos_header, nt_headers);
	//Sanity check the image magic values...
	if (dos_header.e_magic != IMAGE_DOS_SIGNATURE || nt_headers.Signature != IMAGE_NT_SIGNATURE ||
		nt_headers.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC) {
		printf(StrA("apex(%u) Incorrect magic values: the image base address is incorrect!\n"), gamePID);
		return false;
	}
	// If TimeDateStamp and CheckSum match then our offsets are probably up-to-date
	// This can also happen if the base address points to the wrong image in memory
	if (nt_headers.FileHeader.TimeDateStamp == TimeDateStamp1 && nt_headers.OptionalHeader.CheckSum == CheckSum1) {
		printf(StrA("nt_headers.FileHeader.TimeDateStamp:%x\n"), nt_headers.FileHeader.TimeDateStamp);
		printf("nt_headers.OptionalHeader.CheckSum:%x\n", nt_headers.OptionalHeader.CheckSum);
		printf(StrA("apex(%u) Gamedata TimeDateStamp and CheckSum matched!.\n"), gamePID);
		return true;
	}
	printf(StrA("apex(%u) Gamedata mismatch! Please update the offsets.\n"), gamePID);
	// Wait a minute to give the game a chance to decrypt itself
	printf(StrA("apex(%u) Proceeding to dump the game executable in ~1 second.\n"), gamePID);
	Sleep(1000);
	// Dump the game binary from memory
	const size_t target_len = nt_headers.OptionalHeader.SizeOfImage;
	auto target = std::unique_ptr<uint8_t[]>(new uint8_t[target_len]);
	if (read_array(gamePID, hGameModule, target.get(), target_len)) {
		// Fixup section headers...
		auto pnt_headers = reinterpret_cast<PIMAGE_NT_HEADERS64>(target.get() + dos_header.e_lfanew);
		auto section_headers = reinterpret_cast<PIMAGE_SECTION_HEADER>(
			target.get() +
			static_cast<size_t>(dos_header.e_lfanew) +
			static_cast<size_t>(FIELD_OFFSET(IMAGE_NT_HEADERS, OptionalHeader)) +
			static_cast<size_t>(nt_headers.FileHeader.SizeOfOptionalHeader));
		for (size_t i = 0; i < nt_headers.FileHeader.NumberOfSections; i += 1) {
			auto& section = section_headers[i];
			// Rewrite the file offsets to the virtual addresses
			section.PointerToRawData = section.VirtualAddress;
			section.SizeOfRawData = section.Misc.VirtualSize;
			// Rewrite the base relocations to the ".reloc" section
			if (!memcmp(section.Name, ".reloc\0\0", 8)) {
				pnt_headers->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC] = {
					section.VirtualAddress,
					section.Misc.VirtualSize,
				};
			}
		}
		const auto dump_file = CreateFileW(StrW(L"r5apex.bin"), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_COMPRESSED, NULL);
		if (dump_file != INVALID_HANDLE_VALUE) {
			if (!WriteFile(dump_file, target.get(), static_cast<DWORD>(target_len), NULL, NULL)) {
				printf(StrA("apex(%u) Error writing r5apex.bin: %u\n"), gamePID, GetLastError());
			}
			CloseHandle(dump_file);
		}
		else {
			printf(StrA("apex(%u) Error writing r5apex.bin: %u\n"), gamePID, GetLastError());
		}
		printf(StrA("apex(%u) Wrote r5apex.bin!\n\n"), gamePID);
	}
	else {
		printf(StrA("apex(%u) Error reading the image from memory!\n"), gamePID);
	}

	return false;
}

DWORD WINAPI RecoilControlThread(LPVOID lpParam) {
	char* mySelfData = (char*)malloc(0x44b8 + 160);
	while (true) {
		if (!appConfigs.RecoilControl) {
			Sleep(100);
			continue;
		}
		readMem(gamePID, MySelfPoint, 0x44b8 + 160, mySelfData);
		Vec3D punch = *(Vec3D*)&mySelfData[m_vecPunchWeapon_Angle];
		if (punch.x != 0 || punch.y != 0) {
			Vec3D zeroPunch = { 0.f, 0.f, 0.f };
			writeVec3D(MySelfPoint + m_vecPunchWeapon_Angle, &zeroPunch);
		}
		usleep(1000);
	}
	return 0;
}