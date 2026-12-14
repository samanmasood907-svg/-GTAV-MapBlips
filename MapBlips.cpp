#include "inc/main.h"
#include <vector>
#include <cstring>

template <typename T>
UINT64 ToArg(T val) {
    UINT64 res = 0;
    std::memcpy(&res, &val, sizeof(T));
    return res;
}

int AddBlipForCoord(float x, float y, float z) {
    nativeInit(0x5A039BB0BCA604B6);
    nativePush64(ToArg(x));
    nativePush64(ToArg(y));
    nativePush64(ToArg(z));
    return *reinterpret_cast<int*>(nativeCall());
}

void SetBlipSprite(int blip, int sprite) {
    nativeInit(0xDF735600A4696DAF);
    nativePush64(ToArg(blip));
    nativePush64(ToArg(sprite));
    nativeCall();
}

void SetBlipAsShortRange(int blip, BOOL toggle) {
    nativeInit(0xBE8BE4FE60E27B72);
    nativePush64(ToArg(blip));
    nativePush64(ToArg(toggle));
    nativeCall();
}

void BeginTextCommandSetBlipName(const char* label) {
    nativeInit(0xF9113A30DE5C6670);
    nativePush64(ToArg(label));
    nativeCall();
}

void AddTextComponentString(const char* text) {
    nativeInit(0x6C188BE134E074AA);
    nativePush64(ToArg(text));
    nativeCall();
}

void EndTextCommandSetBlipName(int blip) {
    nativeInit(0xBC38B49BCB83BC9B);
    nativePush64(ToArg(blip));
    nativeCall();
}

struct ShopLocation {
    float x, y, z;
    int sprite;
    const char* name;
};

std::vector<ShopLocation> shops = {
    // Ammu-Nation (چەکفرۆشەکان - 110)
    { 21.0f, -1107.2f, 29.8f, 110, "Ammu-Nation" },
    { 252.3f, -50.0f, 69.9f, 110, "Ammu-Nation" },
    { 842.4f, -1033.4f, 28.1f, 110, "Ammu-Nation" },
    { -662.1f, -935.3f, 21.8f, 110, "Ammu-Nation" },
    { -1305.3f, -394.0f, 36.6f, 110, "Ammu-Nation" },
    { -3171.7f, 1087.6f, 20.8f, 110, "Ammu-Nation" },
    { -1117.5f, 2698.6f, 18.5f, 110, "Ammu-Nation" },
    { 1693.4f, 3759.5f, 34.7f, 110, "Ammu-Nation" },
    { -330.2f, 6083.8f, 31.4f, 110, "Ammu-Nation" },
    { 2567.6f, 294.3f, 108.7f, 110, "Ammu-Nation" },
    { 810.2f, -2157.3f, 29.6f, 110, "Ammu-Nation" },

    // Clothing Stores (فرۆشگای جلوبەرگ - 73)
    { 72.3f, -1399.1f, 29.3f, 73, "Binco Clothing" },
    { -703.8f, -152.3f, 37.4f, 73, "Ponsonbys" },
    { -167.9f, -299.0f, 39.7f, 73, "Ponsonbys" },
    { 428.7f, -800.1f, 29.4f, 73, "Binco Clothing" },
    { -829.4f, -1073.7f, 11.3f, 73, "Binco Clothing" },
    { -1447.8f, -242.5f, 49.8f, 73, "Ponsonbys" },
    { 11.6f, 6514.2f, 31.8f, 73, "Discount Store" },
    { 123.6f, -219.4f, 54.5f, 73, "Suburban" },
    { 1696.3f, 4829.3f, 42.0f, 73, "Discount Store" },
    { 618.1f, 2759.6f, 42.0f, 73, "Suburban" },
    { 1190.6f, 2713.4f, 38.2f, 73, "Discount Store" },
    { -1193.4f, -772.3f, 17.3f, 73, "Suburban" },
    { -3172.5f, 1048.1f, 20.8f, 73, "Discount Store" },
    { -1108.4f, 2708.9f, 19.1f, 73, "Discount Store" },

    // Los Santos Customs (گەراجی چاککردنەوە - 72)
    { -362.0f, -132.0f, 38.6f, 72, "Los Santos Customs" },
    { -1155.5f, -2007.1f, 13.1f, 72, "Los Santos Customs" },
    { 731.8f, -1088.8f, 22.1f, 72, "Los Santos Customs" },
    { 1175.0f, 2640.2f, 37.7f, 72, "Los Santos Customs" },
    { 110.9f, 6626.3f, 31.7f, 72, "Beeker's Garage" },

    // Barber Shops (سەرتاشخانە - 71)
    { -814.3f, -183.8f, 37.5f, 71, "Barber Shop" },
    { 136.8f, -1708.4f, 29.2f, 71, "Barber Shop" },
    { -1282.6f, -1116.8f, 6.9f, 71, "Barber Shop" },
    { 1931.5f, 3729.7f, 32.8f, 71, "Barber Shop" },
    { 1212.8f, -472.9f, 66.2f, 71, "Barber Shop" },
    { -32.9f, -152.3f, 57.0f, 71, "Barber Shop" },
    { -278.1f, 6228.5f, 31.6f, 71, "Barber Shop" }
};

void CreateShopBlips() {
    for (const auto& shop : shops) {
        int blip = AddBlipForCoord(shop.x, shop.y, shop.z);
        SetBlipSprite(blip, shop.sprite);
        SetBlipAsShortRange(blip, TRUE);
        BeginTextCommandSetBlipName("STRING");
        AddTextComponentString(shop.name);
        EndTextCommandSetBlipName(blip);
    }
}

void ScriptMain() {
    WAIT(3000);
    CreateShopBlips();
    while (true) {
        WAIT(1000);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        scriptRegister(hInstance, ScriptMain);
        break;
    case DLL_PROCESS_DETACH:
        scriptUnregister(hInstance);
        break;
    }
    return TRUE;
}
