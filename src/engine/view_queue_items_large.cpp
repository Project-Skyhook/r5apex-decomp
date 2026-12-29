// Source Engine: CVRenderView::DrawItems enqueues batched view draw commands onto the render queue.

#include "tier0/platform.h"
#include <string.h>

struct ViewItem
{
    byte data[40];
};

struct QueuedView
{
    byte data[512];
};

struct ViewCommand
{
    void (*callback)();
    QueuedView *view;
    unsigned count;
    ViewItem *items;
    unsigned flags;
};

struct ViewQueue
{
    void *pad;
    byte *base;
    unsigned offset;
};

struct QueueSetting
{
    byte pad[0x6c];
    int enabled;
};

extern int (*IsViewQueueActive)();
extern QueueSetting *g_pQueueSetting;
extern size_t g_ViewQueueStart, g_ViewQueueSize;
extern void *(*AllocViewData)(unsigned, int);
extern ViewQueue *(*ReserveViewCommand)(void (*)(ViewQueue *), int, int);
extern void (*CommitViewCommand)(int);
extern "C" void CopyView_14029F1E0(QueuedView *, const QueuedView *);
extern "C" void ExecuteViewCommand_1402A0310(ViewQueue *);
extern "C" void ViewCallback_14027B390();
extern "C" void DrawViewItems_1401FAE50(void *, unsigned, ViewItem *, unsigned);
extern "C" void DrawView_1401FAB90(const QueuedView *, void *, unsigned, ViewItem *);

// @decomp va=0x140285d50 symbol=CVRenderView_DrawItems_140285D50 status=cleaned name=CVRenderView::DrawItems subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_DrawItems_140285D50(void *, const QueuedView *view, void *context, unsigned count, ViewItem *items, unsigned flags)
{
    if (IsViewQueueActive() && g_pQueueSetting->enabled)
    {
        ViewItem *copy;
        if (!items || size_t(items) - g_ViewQueueStart < g_ViewQueueSize)
            copy = items;
        else if (count)
        {
            copy = static_cast<ViewItem *>(AllocViewData(count * sizeof(ViewItem), 8));
            memcpy(copy, items, count * sizeof(ViewItem));
        }
        else
            copy = nullptr;

        auto *snapshot = static_cast<QueuedView *>(AllocViewData(sizeof(QueuedView), 64));
        CopyView_14029F1E0(snapshot, view);
        auto *queue = ReserveViewCommand(ExecuteViewCommand_1402A0310, sizeof(ViewCommand), 7);
        auto *cmd = reinterpret_cast<ViewCommand *>(queue->base + queue->offset);
        memset(cmd, 0, sizeof(*cmd));
        cmd->callback = ViewCallback_14027B390;
        cmd->view = snapshot;
        cmd->count = count;
        cmd->items = copy;
        cmd->flags = flags;
        CommitViewCommand(sizeof(ViewCommand));
    }
    else if (flags & 0x2c000000)
        DrawViewItems_1401FAE50(context, count, items, flags);
    else
        DrawView_1401FAB90(view, context, count, items);
}
