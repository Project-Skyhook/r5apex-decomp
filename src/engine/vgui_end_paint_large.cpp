// Source Engine: Finalizes and flushes the active VGUI paint pass.
#include "tier0/platform.h"
#include <string.h>

struct GuiPaintEntry
{
    byte pad[0x16];
    unsigned short token;
};

struct GuiPaintState
{
    GuiPaintEntry *entry;
    byte pad[8];
    unsigned result;
    unsigned short token;
    byte reserved;
    bool active;
    byte mask;
};

struct PaintCommand
{
    void (*callback)();
    unsigned short type;
};

struct PaintQueue
{
    void *pad;
    byte *data;
    unsigned offset;
};

extern GuiPaintState g_GuiPaint;
extern byte g_GuiFlags;
extern "C" unsigned FinishGuiEntry_1402FD710(GuiPaintEntry *, int, int);
extern "C" void ExecutePaintCommand_14029FC10(PaintQueue *);
extern "C" void PaintCallback_1402FE300();
extern PaintQueue *(*ReservePaintCommand)(void (*)(PaintQueue *), int, int);
extern void (*CommitPaintCommand)(int);

// @decomp va=0x14027ae80 symbol=EndGuiPaint_14027AE80 status=cleaned name=EndGuiPaint subsys=engine_core
extern "C" DECOMP_NOINLINE void EndGuiPaint_14027AE80()
{
    if (!g_GuiPaint.active)
        return;

    g_GuiPaint.entry->token = g_GuiPaint.token;
    g_GuiPaint.result = FinishGuiEntry_1402FD710(g_GuiPaint.entry, 0, 0);
    g_GuiPaint.entry = nullptr;
    g_GuiFlags &= ~g_GuiPaint.mask;
    g_GuiPaint.active = false;

    auto *queue = ReservePaintCommand(ExecutePaintCommand_14029FC10, sizeof(PaintCommand), 7);
    auto *cmd = reinterpret_cast<PaintCommand *>(queue->data + queue->offset);
    memset(cmd, 0, sizeof(*cmd));
    cmd->callback = PaintCallback_1402FE300;
    cmd->type = 12;
    CommitPaintCommand(sizeof(PaintCommand));
}
