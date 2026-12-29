#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Key
{
    const char* name;
    void* texture;
};
struct Node
{
    int left, right, parent, color;
    Key key;
};
struct Tree
{
    bool (*less)(const Key*, const Key*);
    Node* nodes;
    u64 capacity, grow;
    int root;
};
extern "C" Tree g_Textures_1422CD618;
extern "C" Node* GetNode_140711BF0(Tree*, int);
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE void SetName(char* output, const char* name)
{
    strncpy(output, name, 256);
    output[255] = 0;
}
}

// @decomp va=0x1409a3390 symbol=GetButtonBackgroundTexture_1409A3390 status=cleaned name=MixedFontMessage::GetButtonBackgroundTexture subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* GetButtonBackgroundTexture_1409A3390(const char* button, bool* showLabel)
{
    if (showLabel)
        *showLabel = false;
    char output[256];
    if (!strcmp(button, "X_BUTTON")
        || !strcmp(button, "Y_BUTTON")
        || !strcmp(button, "A_BUTTON")
        || !strcmp(button, "B_BUTTON")
        || !strcmp(button, "L_SHOULDER")
        || !strcmp(button, "R_SHOULDER")
        || !strcmp(button, "BACK")
        || !strcmp(button, "START")
        || !strcmp(button, "STICK1")
        || !strcmp(button, "STICK2")
        || !strcmp(button, "L_TRIGGER")
        || !strcmp(button, "R_TRIGGER")
        || !strcmp(button, "UP")
        || !strcmp(button, "DOWN")
        || !strcmp(button, "LEFT")
        || !strcmp(button, "RIGHT"))
        return nullptr;
    if (!strcmp(button, "MOUSE1"))
        SetName(output, "icon_mouseLeft");
    else if (!strcmp(button, "MOUSE2"))
        SetName(output, "icon_mouseRight");
    else if (!strcmp(button, "MOUSE3"))
        SetName(output, "icon_mouseThree");
    else if (!strcmp(button, "MWHEELUP"))
        SetName(output, "icon_mouseWheel_up");
    else if (!strcmp(button, "MWHEELDOWN"))
        SetName(output, "icon_mouseWheel_down");
    else if (!strcmp(button, "UPARROW"))
        SetName(output, "icon_key_up");
    else if (!strcmp(button, "LEFTARROW"))
        SetName(output, "icon_key_left");
    else if (!strcmp(button, "DOWNARROW"))
        SetName(output, "icon_key_down");
    else if (!strcmp(button, "RIGHTARROW"))
        SetName(output, "icon_key_right");
    else
    {
        const char* name;
        if (!Compare_140466D30(button, "SEMICOLON") || !Compare_140466D30(button, "F10")
            || !Compare_140466D30(button, "F11") || !Compare_140466D30(button, "F12")
            || s64(strlen(button)) <= 2)
            name = "icon_key_generic";
        else
            name = "icon_key_wide";
        SetName(output, name);
        if (showLabel)
            *showLabel = true;
    }
    Key key;
    key.name = output;
    auto& tree = g_Textures_1422CD618;
    int index = tree.root;
    while (index != -1)
    {
        if (tree.less(&key, &tree.nodes[index].key))
            index = GetNode_140711BF0(&tree, index)->left;
        else if (tree.less(&tree.nodes[index].key, &key))
            index = GetNode_140711BF0(&tree, index)->right;
        else
            break;
    }
    return index != -1 ? tree.nodes[index].key.texture : nullptr;
}
