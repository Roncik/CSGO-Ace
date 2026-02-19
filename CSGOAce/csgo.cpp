#include <windows.h>
#include <iostream>
#include "MemMan.h"
#include "csgo.hpp"
#include <math.h>


MemMan MemClass;

using namespace hazedumper::signatures;
using namespace hazedumper::netvars;

struct Vec3
{
	float x, y, z;

	Vec3 operator-(Vec3 d)
	{
		return { x + d.x, y + d.y, z + d.z };
	}
	Vec3 operator+(Vec3 d)
	{
		return { x - d.x, y - d.y, z - d.z };
	}
	Vec3 operator*(float d)
	{
		return { x * d, y * d, z * d };
	}
};

struct Values
{
	uintptr_t lPlayer;
	uintptr_t gameModule;
	uintptr_t Proccess;
	uintptr_t GlowObject;
	uintptr_t GlowIndex;
	uintptr_t Entity;
	uintptr_t ETeam;
	uintptr_t lTeam;
	uintptr_t EHealth;
	uintptr_t flag;
	uintptr_t GameModule;
	uintptr_t eHealth;
	uintptr_t lHealth;
	uintptr_t eTeam;
	uintptr_t TargetEntity;
	uintptr_t eBoneMatrix;
	uintptr_t lBoneMatrix;
	Vec3 lLocation;
	Vec3 eLocation;
	Vec3 TargetLoc;
	Vec3 LocalHeadPos;
	Vec3 EnemyHeadPos;
	uintptr_t ClientState;
	uintptr_t EngineModule;
	Vec3 ViewAngles;
	Vec3 MyPos;
	Vec3 ViewOffset;
	Vec3 DeltaVector;
	bool bdormant;
	float DeltaVectorLength;
	float currpitch;
	float curryaw;
	float pitch;
	float yaw;
	double PI = 3.14159265359;
}val;

struct Offsets
{
	uintptr_t LocalPlayer = hazedumper::signatures::dwLocalPlayer;
	uintptr_t GlowIndex = hazedumper::netvars::m_iGlowIndex;
	uintptr_t GlowObjectManager = hazedumper::signatures::dwGlowObjectManager;
	uintptr_t TeamNum = hazedumper::netvars::m_iTeamNum;
	uintptr_t EntityList = hazedumper::signatures::dwEntityList;
	uintptr_t Health = hazedumper::netvars::m_iHealth;
	uintptr_t IsDefusing = hazedumper::netvars::m_bIsDefusing;
	uintptr_t FlashDur = hazedumper::netvars::m_flFlashDuration;
	uintptr_t flags = hazedumper::netvars::m_fFlags;
	uintptr_t fJump = hazedumper::signatures::dwForceJump;
}offsets;

struct Status
{
	bool GlowHack = false;
	bool AntiFlash = false;
	bool BunnyHop = false;
	bool Aimbot = false;
}status;

struct GlowStructure
{
	BYTE base[4]; 
	float red;
	float green;
	float blue;
	float alpha;
	BYTE buffer[16];
	bool renderWhenOccluded;
	bool renderWhenUnOccluded;
	bool fullBloom;
	BYTE buffer2[5];
	int glowStyle;
}Glowstruct;



void Glow()
{
	val.GlowObject = MemClass.readMem<uintptr_t>(val.gameModule + offsets.GlowObjectManager);
	


	for (int i = 1; i < 64; i++) // i represents entity ID
	{
		val.Entity = MemClass.readMem<uintptr_t>(val.gameModule + offsets.EntityList + i * 0x10); // Entities are displaced by 0x10 so by multiplying i we get ptrs to all entities under 64

		if (val.Entity != NULL)
		{
			val.GlowIndex = MemClass.readMem<uintptr_t>(val.Entity + offsets.GlowIndex);
			val.EHealth = MemClass.readMem<uintptr_t>(val.Entity + offsets.Health);
			val.lTeam = MemClass.readMem<uintptr_t>(val.lPlayer + offsets.TeamNum);
			val.ETeam = MemClass.readMem<uintptr_t>(val.Entity + offsets.TeamNum);

			if (val.lTeam == val.ETeam)
			{
				MemClass.writeMem<float>(val.GlowObject + ((val.GlowIndex * 0x38) + 0x8), val.EHealth * -0.01 + 1); // red glow colour
				MemClass.writeMem<float>(val.GlowObject + ((val.GlowIndex * 0x38) + 0xC), val.EHealth * 0.01); // green glow colour
				MemClass.writeMem<float>(val.GlowObject + ((val.GlowIndex * 0x38) + 0x10), 0); // blue glow colour
				MemClass.writeMem<float>(val.GlowObject + ((val.GlowIndex * 0x38) + 0x14), 1.7); // glow Alpha transparency
			}
			else
			{
				MemClass.writeMem<float>(val.GlowObject + ((val.GlowIndex * 0x38) + 0x8), val.EHealth * -0.01 + 1); // red glow colour
				MemClass.writeMem<float>(val.GlowObject + ((val.GlowIndex * 0x38) + 0xC), val.EHealth * 0.01); // green glow colour
				MemClass.writeMem<float>(val.GlowObject + ((val.GlowIndex * 0x38) + 0x10), 0); // blue glow colour
				MemClass.writeMem<float>(val.GlowObject + ((val.GlowIndex * 0x38) + 0x14), 1.7); // glow Alpha transparency
			}
			MemClass.writeMem<bool>(val.GlowObject + ((val.GlowIndex * 0x38) + 0x28), true); // glow
			MemClass.writeMem<bool>(val.GlowObject + ((val.GlowIndex * 0x38) + 0x29), false); // glow
		}
	}
}

int GetClosestEnemy()
{
	float ClosestDistance = 1000000.0f;
	int ClosestDistanceIndex = -1;

	for (int i = 1; i < 64; i++)
	{
		val.Entity = MemClass.readMem<uintptr_t>(val.gameModule + dwEntityList + i * 0x10);
		val.lLocation = MemClass.readMem<Vec3>(val.lPlayer + m_vecOrigin);
		val.eLocation = MemClass.readMem<Vec3>(val.Entity + m_vecOrigin);
		val.eHealth = MemClass.readMem<uintptr_t>(val.Entity + m_iHealth);
		val.lHealth = MemClass.readMem<uintptr_t>(val.lPlayer + m_iHealth);
		val.lTeam = MemClass.readMem<uintptr_t>(val.lPlayer + m_iTeamNum);
		val.eTeam = MemClass.readMem<uintptr_t>(val.Entity + m_iTeamNum);

		if (val.eTeam == val.lTeam)
		{
			continue;
		}
		if (val.eHealth < 1 || val.lHealth < 1)
		{
			continue;
		}
		float ActDistance = sqrt(pow((val.eLocation.x - val.lLocation.x), 2) + pow((val.eLocation.y - val.lLocation.y), 2) + pow((val.eLocation.z - val.lLocation.z), 2));
		if (ActDistance < ClosestDistance)
		{
			ClosestDistance = ActDistance;
			ClosestDistanceIndex = i;
		}
		else
			continue;





	}
	if (ClosestDistanceIndex == -1)
		return NULL;
	else
		return ClosestDistanceIndex;
}



int main()
{
	val.Proccess = MemClass.getProcess(L"csgo.exe");
	val.gameModule = MemClass.getModule(val.Proccess, L"client.dll");
	val.lPlayer = MemClass.readMem<uintptr_t>(val.gameModule + offsets.LocalPlayer);
	val.EngineModule = MemClass.getModule(val.Proccess, L"engine.dll");

	if (val.lPlayer == NULL)
		while (val.lPlayer == NULL)
			val.lPlayer = MemClass.readMem<uintptr_t>(val.gameModule + offsets.LocalPlayer);
	
	FreeConsole();


	while (true)
	{
		if (GetAsyncKeyState(VK_END) & 1)
			break;
		if (val.lPlayer != NULL)
		{
			if (GetAsyncKeyState(VK_F1) & 1)
			{
				status.Aimbot = !status.Aimbot;
			}
			if (status.Aimbot)
			{
				//GetClosestEnemy();
				//if (GetClosestEnemy() != 0)
				//{
					for (int i = 1; i < 64; i++)
					{
						val.Entity = MemClass.readMem<uintptr_t>(val.gameModule + dwEntityList + i * 0x10);
						val.bdormant = MemClass.readMem<bool>(val.Entity + m_bDormant);
						if (val.bdormant == false)
						{
							val.lLocation = MemClass.readMem<Vec3>(val.lPlayer + m_vecOrigin);
							val.eLocation = MemClass.readMem<Vec3>(val.Entity + m_vecOrigin);
							val.eHealth = MemClass.readMem<uintptr_t>(val.Entity + m_iHealth);
							val.lHealth = MemClass.readMem<uintptr_t>(val.lPlayer + m_iHealth);
							val.lTeam = MemClass.readMem<uintptr_t>(val.lPlayer + m_iTeamNum);
							val.eTeam = MemClass.readMem<uintptr_t>(val.Entity + m_iTeamNum);

							if (val.eTeam == val.lTeam)
							{
								continue;
							}
							if (val.eHealth < 1 || val.lHealth < 1)
							{
								continue;
							}
							val.TargetEntity = MemClass.readMem<uintptr_t>(val.gameModule + dwEntityList + i * 0x10);
							val.TargetLoc = MemClass.readMem<Vec3>(val.TargetEntity + m_vecOrigin);
							val.eBoneMatrix = MemClass.readMem<uintptr_t>(val.TargetEntity + m_dwBoneMatrix);
							val.lBoneMatrix = MemClass.readMem<uintptr_t>(val.lPlayer + m_dwBoneMatrix);
							val.LocalHeadPos.x = MemClass.readMem<float>(val.lBoneMatrix + 0x30 * 8 + 0x0C);
							val.LocalHeadPos.y = MemClass.readMem<float>(val.lBoneMatrix + 0x30 * 8 + 0x1C);
							val.LocalHeadPos.z = MemClass.readMem<float>(val.lBoneMatrix + 0x30 * 8 + 0x2C);
							val.EnemyHeadPos.x = MemClass.readMem<float>(val.eBoneMatrix + 0x30 * 8 + 0x0C);
							val.EnemyHeadPos.y = MemClass.readMem<float>(val.eBoneMatrix + 0x30 * 8 + 0x1C);
							val.EnemyHeadPos.z = MemClass.readMem<float>(val.eBoneMatrix + 0x30 * 8 + 0x2C);
							val.ClientState = MemClass.readMem<uintptr_t>(val.EngineModule + dwClientState);
							val.ViewAngles = MemClass.readMem<Vec3>(val.ClientState + dwClientState_ViewAngles);
							val.MyPos = (val.lLocation + val.ViewOffset);
							val.DeltaVector = { val.EnemyHeadPos.x - val.LocalHeadPos.x, val.EnemyHeadPos.y - val.LocalHeadPos.y, val.EnemyHeadPos.z - 62.0f - val.LocalHeadPos.z + 62.0f };
							val.DeltaVectorLength = sqrt(val.DeltaVector.x * val.DeltaVector.x + val.DeltaVector.y * val.DeltaVector.y + val.DeltaVector.z * val.DeltaVector.z);

							val.currpitch = MemClass.readMem<float>(val.ClientState + dwClientState_ViewAngles);
							val.curryaw = MemClass.readMem<float>(val.ClientState + dwClientState_ViewAngles + 0x4);

							val.pitch = -asin(val.DeltaVector.z / val.DeltaVectorLength) * (180 / val.PI);
							val.yaw = atan2(val.DeltaVector.y, val.DeltaVector.x) * (180 / val.PI);





							if (val.pitch >= -89 && val.pitch <= 89 && val.yaw >= -180 && val.yaw <= 180)
							{
								if (val.currpitch - val.pitch >= -5 && val.currpitch - val.pitch <= 5 && val.curryaw - val.yaw >= -5 && val.curryaw - val.yaw <= 5)
								{
									MemClass.writeMem<float>(val.ClientState + dwClientState_ViewAngles, val.pitch);
									MemClass.writeMem<float>(val.ClientState + dwClientState_ViewAngles + 0x4, val.yaw);
								}
							}
						}
					}
				//}

			}

			if (GetAsyncKeyState(VK_F7) & 1)
			{
				status.GlowHack = !status.GlowHack;
			}

			if (status.GlowHack)
			{
				Glow();
			}
			else
			{
				MemClass.writeMem<bool>(val.GlowObject + ((val.GlowIndex * 0x38) + 0x28), false); // glow
				MemClass.writeMem<bool>(val.GlowObject + ((val.GlowIndex * 0x38) + 0x29), true); // glow
			}
			if (GetAsyncKeyState(VK_F8) & 1)
			{
				status.AntiFlash = !status.AntiFlash;
			}

			if (status.AntiFlash)
			{
				MemClass.writeMem<uintptr_t>(val.lPlayer + offsets.FlashDur, 0);
			}
			if (GetAsyncKeyState(VK_F9) & 1)
			{
				status.BunnyHop = !status.BunnyHop;
			}
			if (status.BunnyHop)
			{
				val.flag = MemClass.readMem<BYTE>(val.lPlayer + offsets.flags);

				if (GetAsyncKeyState(VK_SPACE) && val.flag & (1 << 0))
					MemClass.writeMem<DWORD>(val.gameModule + offsets.fJump, 6);
			}
		}
		else
		{
			val.lPlayer = MemClass.readMem<uintptr_t>(val.gameModule + offsets.LocalPlayer);
		}

		Sleep(1);
	}





	
	return 0;
}