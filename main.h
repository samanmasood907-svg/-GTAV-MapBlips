#pragma once
#include <windows.h>

typedef DWORD Void;
typedef DWORD Any;
typedef DWORD uint;
typedef DWORD Hash;
typedef int Entity;
typedef int Player;
typedef int FireId;
typedef int Ped;
typedef int Vehicle;
typedef int Cam;
typedef int CarGenerator;
typedef int Group;
typedef int Train;
typedef int Pickup;
typedef int Object;
typedef int Weapon;
typedef int Interior;
typedef int Blip;
typedef int Texture;
typedef int TextureDict;
typedef int CoverPoint;
typedef int Camera;
typedef int TaskSequence;
typedef int ColourIndex;
typedef int Sphere;
typedef int ScrHandle;

#define IMPORT __declspec(dllimport)

IMPORT void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
IMPORT void scriptRegisterAdditionalThread(HMODULE module, void(*LP_SCRIPT_MAIN)());
IMPORT void scriptUnregister(HMODULE module);
IMPORT void scriptUnregister(void(*LP_SCRIPT_MAIN)());

IMPORT void nativeInit(UINT64 hash);
IMPORT void nativePush64(UINT64 val);
IMPORT PUINT64 nativeCall();

static void WAIT(DWORD time) { scriptWait(time); }
IMPORT void scriptWait(DWORD time);
IMPORT void keyboardHandlerRegister(void(*handler)(DWORD, WORD, BYTE, BOOL, BOOL, BOOL, BOOL));
IMPORT void keyboardHandlerUnregister(void(*handler)(DWORD, WORD, BYTE, BOOL, BOOL, BOOL, BOOL));

IMPORT UINT64* getGlobalPtr(int globalId);
IMPORT int worldGetAllVehicles(int* arr, int arrSize);
IMPORT int worldGetAllPeds(int* arr, int arrSize);
IMPORT int worldGetAllObjects(int* arr, int arrSize);
IMPORT int worldGetAllPickups(int* arr, int arrSize);

IMPORT BYTE* getScriptHandleBaseAddress(int handle);
IMPORT int createTexture(const char* texFileName);
IMPORT void drawTexture(int id, int index, int level, int time, float sizeX, float sizeY, float centerX, float centerY, float posX, float posY, float rotation, float screenHeightScaleFactor, float r, float g, float b, float a);
IMPORT void presentCallbackRegister(void(*cb)(void*));
IMPORT void presentCallbackUnregister(void(*cb)(void*));
IMPORT int getGameVersion();
