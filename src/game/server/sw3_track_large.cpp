// Server CPathTrack path track spawn.
namespace PathTrack
{
struct Vector { float x, y, z; };
struct Track
{
    char pad[0x328];
    char collision[0xb10 - 0x328];
    Track* next;
    Track* previous;
};
extern void SetSolid_140B72690(void*, int);
extern void SetBounds_140B73330(void*, const Vector&, const Vector&);
}
using namespace PathTrack;

// @decomp va=0x140d763f0 symbol=PathTrackSpawn status=cleaned name=CPathTrack::vfunc_23 subsys=server_and_world
extern "C" void PathTrackSpawn(Track* track)
{
    SetSolid_140B72690(track->collision, 0);
    SetBounds_140B73330(track->collision, {-8.0f, -8.0f, -8.0f}, {8.0f, 8.0f, 8.0f});
    track->next = nullptr;
    track->previous = nullptr;
}
