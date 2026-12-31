# MSVC x64 matching notes

Use `python tools/probe_msvc.py` to repeat the isolated tests below. It prints the compiler path, project flags and results for each setting. Measurements use the portable 14.13.26128 toolset, compiler 19.13.26132.1, on x64. Each probe is a separate non-inlined function in a common COFF unit. A linked build can make different choices.

## Loop form

The probe sums unsigned words with unsigned wraparound. Both indexed loops have the same exit test, index increment and loads.

| Flags | Indexed for | Indexed while | Pointer with countdown |
| --- | ---: | ---: | ---: |
| Project defaults including /O2 /Ot | 236 B | 236 B | 28 B |
| Replace /Ot with /Os | 21 B | 21 B | 18 B |

The two indexed functions were byte identical under all four tested flag sets. If the target loop is scalar and the candidate has a long vector path, check the induction variable and termination condition before trying syntax changes. The pointer version changes both together. This test does not isolate which change matters.

## Switch dispatch

The probe switches on an unsigned input, starts at zero, calls a different external handler per case and returns -1 by default. It tests 2 through 20 cases. An indirect jump in the emitted body is the signal for table dispatch.

| Flags | Case strides 1, 2, 4, 8, 16 | Case strides 64, 256 |
| --- | --- | --- |
| Default | Indirect jump at 6 through 20 cases | None observed |
| Replace /Ot with /Os | None observed | None observed |
| Replace /fp:fast with /fp:precise | Same as default | Same as default |
| Add /d2SSAOptimizer- | Same as default | Same as default |

Six is specific to these handler calls. Shared destinations, constant results, extra work in each case and other densities need separate probes. A table of return values can use a load without any indirect branch.

## Floating point

- Under default `/fp:fast`, `x * 0.0f` produces a zeroing `xorps` and a return. With `/fp:precise`, a scoped `#pragma float_control(precise, on, push)` followed by a matching pop, or `/d2SSAOptimizer-`, the multiplication remains.
- The companion `x / x` probe keeps `divss` under every tested flag set.
- Check NaNs, infinities and signed zero before changing a floating-point expression. Use a narrow setting only when justified by the target. A flag can affect unrelated functions in the same unit.

## Reproduced matches

| Source | Symptom | What worked |
| --- | --- | --- |
| [SetEntry](src/game/client/client_entry_update.cpp) | Four differing bytes in 199 | Store type before flags. Both are independent integer fields supplied by value. |
| [ComputeAtlasBounds](src/particles/atlas_bounds.cpp) | Eleven differences in 179 bytes, including exchanged SIMD registers | Capture the region size once before computing height and reuse it for the right bound. |
| [EntityListLevelShutdown](src/game/server/entity_list_level_shutdown.cpp) | External helper call produced 162 bytes for a 144-byte target | Share the listener implementation and compile the actual local helper under LTCG with the unit's optimizer setting. Verify helper and caller separately. |
| [WorldToCollisionSpace](src/particles/collision_world_to_local.cpp) | Both shapes produced 300 bytes. An early return after the unrotated path gave 65.67% with the first difference at +0xb0 | Use if/else with a common return of the output pointer. Keep the input and matrix transfers unchanged. |
| [GetPlayerVarTime](src/game/server/player_var_time.cpp) | Subscripting separately with an int produced 280 bytes and split the descriptor address calculation across the branches | Widen the checked index once before testing the entity. Both ptrdiff_t and size_t produced the exact 275 bytes for this nonnegative index. Try `--mode wide` for repeated immutable indices. |
| [Chroma_InitTracks](src/engine/chroma_tracks.cpp) | Four bytes differed in a 5,521-byte initializer with `/fp:precise /d2SSAOptimizerCFG- /d2SSAOptimizer-` | Apply `PointerOps::ThroughCarry` to the address of the current frame in the shared sampling loop. Merging the two distinct callbacks that share one destination removed a relocation and dropped the score to 96.45%. |
| [CheckRangeSchedule](src/game/server/ai/range_schedule.cpp) | With `/fp:precise`, passing the already loaded index through SIMD left RAX in the sign extension and multiply at +0x40 and +0x4a | Pass the NPC pointer through SIMD before loading its settings index. MSVC uses RCX for both operations and matches all 254 bytes. |
| [HudMenu::Reset](src/gameui/hud_menu_reset.cpp) | With default flags, converting raw offsets to typed panel slots scheduled the first extra element load after the store at +0xbd7 | Read the first extra element into a local before clearing the independent state fields. The load returns to +0xbd0 and all 6,672 bytes match. |
| [WriteItem](src/vscript/write_item.cpp) and [WriteRecord](src/codecs/miles/write_record.cpp) | With default flags, a 32-bit insertion result reversed the operands of the packed handle OR. Three bytes differed in each writer, starting at +0x267 and +0x271 respectively | Widen the inlined return and immediately narrow it back to the unsigned handle. Use `u64` for the item and `s64` for the job. Widening all recursive record insertions left 26 bytes different. |
| [WriteClosure](src/vscript/write_closure.cpp) | With default flags, saving the entries pointer before the loop moved the load ahead of the count test at +0xf3. Nine bytes differed | Read the entries pointer through the SIMD helper inside the loop. The count test now precedes the load and all 525 bytes match. Keep the ordinary lookup for the other image writers. |
| [CollisionToWorldSpace](src/particles/collision_local_to_world.cpp) | With default flags, a single pointer local put the matrix load ahead of the point load at +0x8e, leaving 15 bytes different | Bind the returned transform and its matrix array separately. With the same if/else as the inverse transform all 300 bytes match. |
| [FindOrReserveResource](src/materialsystem/resource_table_reserve.cpp) | With default flags, staging the second slot array read left seven bytes different because the key lived in R14 instead of R15 | Save the lock address immediately before acquiring it. Pass that same address through the carry helper on release. Both paths now match across 292 bytes. |
| [DestroyInstance](src/vscript/sq_destroy_instance.cpp) | With default flags, widening the field count after releasing the class exchanged RBX and RSI across the loop at +0x62 | Widen the unsigned field count before releasing the class, retaining the 32-bit nonzero test. All 319 bytes match. |

## Draft search

Run `python tools/find_easy_unmatched.py --callers --include-wip --min-size 1 --max-size 1023` to rank candidates by distinct callers in the live source tree. This estimates reach from direct calls and tail jumps. Indirect calls are omitted. Check current assignments before working on listed drafts.

The default search range is 1 to 1,023 bytes. Use `--max-size 255` for the smaller subset. Try `--rounds 2 --retry-floor 85` to give an improving draft another pass once it reaches 85%. Only the strongest improvement per unsolved address advances. Search stops when no candidate qualifies. The floor affects search effort only.

Install the optional C++ parser locally with `python -m pip install --only-binary=:all: --target build/ast_deps libclang==18.1.1`. Put one draft path per line relative to `build/wip` in a list. Run `python tools/search_drafts.py --list build/shorts.txt --mode ast`. This uses typed C++ expressions to try independent store order and repeated field reads. Parser diagnostics, unsupported expressions and missing headers limit coverage. Clang proposes edits and the configured MSVC compiler scores them.

Use `--mode fields` to try a carry or SIMD transfer on a pointer or array field where it is indexed or used to access another member. This uses the same parser and tests up to 20 sites per function. Each edit changes a single read. Review the best candidate for additional changes to control flow or local declarations before rerunning strict checks.

Use `--mode calls` for individual pointer arguments or pairs of pointer arguments at direct calls. The parser skips reference parameters, variadic tails and arguments containing calls. It limits each function to 20 groups. For a ranked list of deferred drafts, run `python tools/deferred_work.py --retry-list` and use `--list build/phase2/retries.txt`. If a draft has changed or disappeared, the export recovers the archived contents in a separate file.

With the default flags, passing both output addresses through `PointerOps::ThroughSimd` at the fallback pool counter in `src/engine/private_memory_report.cpp` restored the address load order at +0xc4 in a 738-byte function. Applying the same pair to the fixed pool counter alone left the difference unchanged. Keeping both block counts as ordinary zero-initialized locals emitted two register stores. Declaring them const produced immediate stores and grew the function to 752 bytes.

In `src/game/server/script_stop_observing.cpp`, passing the receiver output address directly saved RDI first. Using `ThroughSimd` on that address saved RBX first and matched all 94 bytes under the default flags.

### Entity handle lookup

Use `--mode handles` to test individual reads and pairs of reads of a 32-bit unsigned handle. The low 16 bits select the slot, the high 16 bits identify its serial, and the invalid value is tested at full width. Keep the validity test, slot extraction and serial check separate when comparing compiler output. The search covers the annotated function and internal helpers defined in the draft, with a maximum of 40 variants.

Three observed changes with the default flags reproduce exact results from the corresponding drafts.

| Source | Change | Before | After |
| --- | --- | ---: | ---: |
| `game/server/ai/ai_local_angles.cpp` | Carry transfer on the slot input | 98.41% | 252 B exact |
| `game/server/ai/ai_navigation_targets.cpp` | Carry transfer on the serial input | 58.27% | 123 B exact |
| `game/client/c_move_parent_or_owner.cpp` | SIMD transfer on both validity and slot inputs | 91.30% | 92 B exact |

In the first example, putting the transfer in the shared `ResolveByIndex` implementation changed the destination of the address calculation at +0x3d from RDI to RDX. Placing it directly inside the slot conversion kept RDI. Check the wider function after simplifying a successful candidate.

For broader searches use `--mode locals pairs late arguments indices scalars single` or `--mode receivers`. The default batch shares compiler launches across up to eight independent object files. Screening can miss a good variant. Recompile the original translation unit in isolation before accepting a result.

Inspect aliasing, volatile access, side effects, object lifetimes and branch conditions. Run the normal exact byte, strict relocation and data-reference checks on the final source. A similar draft stays in scratch space.

### Indexed table addresses

With MSVC 19.13.26132.1, try `python tools/search_drafts.py --list build/shorts.txt --mode tables` when a lookup computes the right index but uses a different register for the base address. This tries one global table access at a time. It also checks internal helpers in the same translation unit.

| Source | Flag changes | Change | Before | After |
| --- | --- | --- | ---: | ---: |
| `game/client/script_deferred_trace.cpp` | Default | Pass the entity table base through `PointerOps::ThroughCarry` on the entity read | 96.05% | 481 B exact |
| `game/server/titan_collision.cpp` | `/d2SSAOptimizer-`, replace `/fp:fast` with `/fp:precise` | Apply the same operation to the driver lookup | 94.40% | 232 B exact |

In `game/server/entity_capabilities.cpp`, the model lookup in `ObjectCaps_140C943F0` needed both the model index and the model interface pointer passed through their respective carry helpers. At the default flags this moved the word load at +0x23 from EDX to ECX and put the sign extension before the interface load. The 487-byte function went from 98.15% to exact. The other 19 callers retain their existing model lookup.

### Quaternion multiplication and aliasing

Under `/GL /LTCG /fp:precise`, `game/client/client_entity_offset.cpp` compiled to 343 bytes with an external quaternion multiply call. Keeping the recursive alias check in a local non-inlined function allowed the compiler to retain values in R10 and R11 across the call. The resulting caller matched all 346 bytes. Moving the recursive call into an inline helper taking a callback lost that register assignment. Share the distinct-output math in `mathlib/quaternion_multiply.h` and check the private multiply body against the 277-byte public version.

### Initializing list storage

With MSVC 19.13.26132.1 and the default flags, the spelling of the aggregate initializer in `src/game/server/sorted_entity_lists.cpp` changes the register allocation in both callers. The storage has three fields, a pointer and two 64-bit counts. Both initializers give them the same values.

| List constructor | SortTouchingEntities | SortEntityClasses |
| --- | ---: | ---: |
| `storage{}` | 841 B | 524 B |
| `storage{nullptr, 0, 0}` | 863 B exact | 557 B exact |

To reproduce this comparison, change only the initializer in a scratch copy and run `python tools/verify_match.py --check-only` on each version. Keep the early exit for empty lists and the final pointer check inside `Purge` unchanged. The first differences in the shorter variants occur in the prologue.

### Boolean conversions and zero comparisons

With MSVC 19.13.26132.1 and the default flags, `python tools/search_drafts.py --list build/shorts.txt --mode guards` tries moving a pointer or 32-bit integer through a carry or SIMD operation at one test. The search also considers internal helper functions. Inspect the call sites before sharing an edit between callers.

| Source | Site | Draft before search | Verified size |
| --- | --- | ---: | ---: |
| `game/server/weapon_ammo_transfer.cpp` | Second operand of the final logical OR, `IndexOps::ThroughCarry(clipUsed)` | 96.94% | 425 B |
| `game/client/c_client_mod_2.cpp` | Section loop condition, `PointerOps::ThroughSimd(section)` | 93.29% | 626 B |
| `game/client/c_datacenter_list_panel.cpp` | Key lookup in `KV_GetInt`, `PointerOps::ThroughCarry(dat)` | 98.20% | 1,000 B |

The list refresh and the ping comparator share the integer lookup. In the comparator, enabling the same carry operation preserved the 334-byte length but changed the first instructions at +0x32. Keep the direct pointer check for that caller. Compare both functions with `python tools/verify_match.py --check-only src/game/client/c_datacenter_list_panel.cpp`.

### Grouping scalar float operations

With MSVC 19.13.26132.1, `python tools/search_drafts.py --list build/shorts.txt --mode floats` adds one pair of parentheses or tries one scalar SSE operation. The search keeps operand order and skips calls, volatile reads and assignments. Review the exact expression and its evaluation order before reusing a result.

| Source | Flag changes | Isolated change | Before | After |
| --- | --- | --- | ---: | ---: |
| `game/server/projectile_safety.cpp` | Replace `/fp:fast` with `/fp:precise` | Use `_mm_sub_ss` for the X displacement only | 98.67% | 827 B exact |
| `game/server/script_validated_extents.cpp` | Add `/fp:precise /d2SSAOptimizer-` | Replace `(x * x)` with `((x * x))` inside the sum of squares | 98.22% | 225 B exact |

Revert just the listed change in a scratch copy, then run `python tools/verify_match.py --check-only` on both versions. The sizes stay fixed. In the projectile query, the first register change appears at +0x242. In the extents check, XMM4 and XMM2 trade places at +0x47. These effects depend on the surrounding expression and compiler flags.

### Animation layer addressing

With MSVC 19.13.26132.1 at the default flags, `game/server/reset_animation_layer.cpp` uses a conditional assignment for a slot of -1. Replacing it with a ternary expression moved the first difference to +0x04 and changed the length from 97 to 99 bytes. Keep the original index as the second argument of `InitLayer_140B424B0`. The offset alone uses the corrected slot. The `arithmetic` search mode tests transfers on pointer and integer operands such as the layer base.

### Separate catch handlers

MSVC can emit a catch handler separately from the main function. A matching main function does not establish that its handler matches. After compiling with `python tools/audit_relocs.py --compile --strict`, run `python tools/audit_catch_layouts.py --json build/catch_layouts.json`. Pass the same source paths to both commands when checking individual files.

This diagnostic checks the lengths of recognized split COFF catch blocks against single-try, single-catch FH3 records. It returns a failure for a different length or an unsupported pair. Equal lengths still require instruction, relocation and unwind checks. Linked units are outside this diagnostic.

### Single-node cleanup

With MSVC 19.13.26132.1 and `/EHsc /fp:precise`, passing the allocation count of one to `SQ_DeallocThunk_b1dd0` in the two allocation templates in `src/vscript/sq_ops_2.cpp` changed four separate cleanup handlers from 36 to 42 bytes. The parent function bytes stayed unchanged. All four handlers matched after resolving the two relative calls in each. To reproduce the length difference in a scratch copy, remove the third argument from the declaration and calls and rerun the catch diagnostic above.

### List initializers and tree addressing

With MSVC 19.13.26132.1 and default flags, changing only the first loop initializer in `src/game/client/c_build_bones_list.cpp` from `PointerOps::ThroughSimd(first)` to `first` changed register allocation from the first instruction. Both bodies were 232 bytes. The plain initializer scored 77.59%. The `reads` search mode includes these loads.

With the same compiler and `/d2SSAOptimizerCFG-`, the 337-byte body in `src/game/client/utl_tree_clear_vectors.cpp` needs a common byte offset for both vector accesses. Using ordinary typed indexing throughout swapped base and index registers at eleven sites starting at +0x6d. Swapping the order of the pointer and offset in `NodeAt` had no effect. Compare scratch copies with `python tools/verify_match.py --check-only` one at a time.

### Cell origin clamping

With MSVC 19.13.26132.1, removing `/fp:fast` and adding `/fp:precise`, the XY send proxy in `src/game/server/send_cell_origin.cpp` uses one floating-point width for both axes. In `send_cell_offset.h`, computing it after the first delta and returning immediately after a negative Y store gives the 317-byte target. Moving the conversion ahead of both deltas changes XMM allocation. Combining both Y stores into one conditional assignment changes the final branch at +0x121. The three-component proxy has its own clamping order and reuses the same cell and history layout.

### Narrow and wide operands

With MSVC 19.13.26132.1, a register transfer on a byte or a 64-bit integer can change allocation even when the compiled length stays fixed. Use `python tools/search_drafts.py --mode sizes --list build/drafts.txt` for this pass. The list contains paths relative to `build/wip`.

| Verified source | Extra flags | Change in a scratch copy | Result with the change |
| --- | --- | --- | --- |
| `engine/complete_flag_names.cpp` | None | Substitute `delta` for `WideOps::ThroughCarry(delta)` | 419 bytes, R9 and R8 exchange roles at +0xd3 |
| `game/server/weapon_mod_mask.cpp` | `/d2SSAOptimizer-` | Substitute `shiftOp` for `WideOps::ThroughSimd(shiftOp)` | 132 bytes, RAX replaces RDX at +0x57 |
| `networksystem/lookup_field.cpp` | None | Substitute `b->mul` for `IndexOps::ThroughSimd(b->mul)` | 288 bytes, RDI and RSI exchange roles at +0x0a |

Run `python tools/verify_match.py --check-only` with each modified file to reproduce the differences. These changes affect the whole function's register allocation, including earlier instructions.

### Stage the result of an expression

MSVC 19.13.26132.1 with the default flags can assign different registers depending on whether a transfer happens before or after an integer conversion or shift. Run `python tools/search_drafts.py --mode results --list build/drafts.txt` for conversions and arithmetic, or use `--mode returns` for call results. Use paths relative to `build/wip`.

To reproduce, make one change in a scratch copy of each source and run `python tools/verify_match.py --check-only` on the copy.

| Verified source | Simplification | Result |
| --- | --- | --- |
| `vgui/utf16_conversion.cpp` | Replace `IndexOps::ThroughSimd(cp >> 6)` with `(cp >> 6)` | 284 bytes, 97.54%, first difference at +0xa8 |
| `game/client/c_effect_attachment.cpp` | Replace `IndexOps::ThroughSimd(static_cast<u16>(handle))` with `static_cast<u16>(handle)` | 317 bytes, 96.21%, first difference at +0x67 |
| `game/client/c_weapon_add_mod.cpp` | Wrap the owner lookup result in `PointerOps::ThroughCarry` | Still exact at 264 bytes |

Keep only the transfers needed by the final source. In the weapon function, passing the output index address through a SIMD register let us use the ordinary lookup declaration. After that change the owner and weapon pointer transfers were redundant.

### Address of a field

With MSVC 19.13.26132.1 and default flags, `vphysics/object_pair_hash.cpp` uses a register transfer on the address of the elements pointer. Replacing `PointerOps::ThroughCarry(&hash->elements)` with `&hash->elements` leaves the size at 347 bytes but changes the first instruction at +0xa5, giving 83.86% similarity. The transfer preserves the address and the single volatile read. Keep the allocator snapshot before initializing the final capacity and flag fields.

Run `python tools/search_drafts.py --mode addresses --list build/drafts.txt` to try these transfers on locals and fields. Use include paths relative to the source root for project headers so the parser can resolve them in scratch copies.

### Array parameters and text truncation

In `engine/debug_overlay_text.cpp`, MSVC 19.13.26132.1 with the default flags generates different instructions for two equivalent truncation checks. With unsigned `written`, the shared helper checks `written > sizeof(overlay->text) - 1` and stages the array address only on the final terminator store. A negative formatting result reaches this path through the unsigned conversion.

| Change in a scratch copy | Entity text | Overlay slot 9 | AddText |
| --- | --- | --- | --- |
| Use `written >= sizeof(overlay->text)` with the same unsigned cast | 98.00% | 98.05% | 97.92% |
| Remove only the pointer transfer on the terminator store | 97.33% | 96.10% | 97.22% |

Run `python tools/verify_match.py --check-only` on the scratch copy. Both changes preserve the 9-byte forwarding thunk. For single-function drafts, `python tools/search_drafts.py --mode pointers --list build/drafts.txt` tests array-to-pointer conversions, pointer arithmetic and indexed addresses. Preserve the array type inside `sizeof`.

### Literal arguments to warning calls

With MSVC 19.13.26132.1 and `/fp:precise`, `SQ_IndexedAsset_140C8A8C0` in `game/server/script_index_checks.cpp` passes the upper bound to the range warning through `IndexOps::ThroughCarry(2)`. Replacing this expression with `2` keeps the length at 205 bytes and swaps the two argument setup instructions at +0x66 and +0x6c. The resulting score is 96.10% with `python tools/verify_match.py --check-only`.

For single-function drafts, `python tools/search_drafts.py --mode literals --list build/drafts.txt` tries transfers on nonzero 32-bit integer arguments, including variadic arguments. The pass skips zero because a pointer argument can depend on its null pointer constant semantics.

## A one-byte difference can change which cleanup runs

MSVC 19.13.26132.1 with the default flags produced two 991-byte versions of `ParticleManager_Shutdown_14072EE70`. With the pointer clear inside the release guard, the jump at offset `0x3c5` targeted `0x3d7`. Moving just the clear after the guard made the jump target `0x3d0` and preserved all other instructions. The compiled code writes the slot even when the pointer starts out null.

The same compiler with the default flags gave two 338-byte versions of `IsEntityVisible_14061D0E0`. An explicit break on the invalid parent handle after the virtual query sends the branch at `0x119` directly to `0x138`. Relying solely on the inlined lookup sends it to `0x131` to clear and retest the owner. Inspect both branch destinations before changing the loop or introducing a register transfer.

Reproduce both accepted forms with `python tools/verify_match.py --check-only src/game/client/c_particle_manager_shutdown.cpp src/game/client/c_entity_visibility.cpp`.

Use `python tools/classify_drafts.py --list build/drafts.txt --limit 8` to find these cases. Supply one path per line relative to `build/wip`. The `branch-target` group requires every reported byte difference to belong to a direct jump with the same opcode and instruction size. A `review` row still needs the usual verification and reference checks.

## Widen before shifting a packed command index

In `src/game/shared/command_registry_find.cpp`, MSVC 19.13.26132.1 with the default flags emits `shr r8, 0x10` when the unsigned index is widened to 64 bits before the shift. Shifting the 32-bit value first gave `shr r8d, 0x10` at offset `0x33` and the same 85-byte length. Keep the transfer on the original unsigned index. The low 16 bits still select the item inside the bucket.

## Scalar SSE zero constructors

MSVC 19.13.26132.1 with `/fp:precise` and `/fp:fast` removed generated
92 and 91 bytes for the two entries in `src/game/shared/graph_capped.cpp`.
Changing only the lower clamp operand from `_mm_set_ss(0.0f)` to
`_mm_setzero_ps()` produced 86 and 85 bytes. Both constructors supply
the same zero lanes. The preferred spelling depends on surrounding uses.
The getter and setter in `src/game/client/c_player_blend.cpp` use different
forms.

Recheck with `python tools/verify_match.py --check-only src/game/shared/graph_capped.cpp`.
For single-function drafts, `python tools/search_drafts.py --mode zeros --list build/drafts.txt --linked`
tries up to twelve individual replacements and one simultaneous replacement
within the selected function. Check shared inline helpers separately.

## Ordering scalar loads and removing pointer staging

For `Ent_ShiftAngles_1407D89D0`, computing Y, X, Z in that order retained
the three component mappings and gave 282 exact bytes. The earlier Y, Z, X
order reached 96.45% in the draft. Recheck the merged unit with
`python tools/verify_match.py --check-only src/studiorender/anim_studio_ops_fpstrict.cpp`.
The `loads` search mode uses Clang to swap adjacent independent scalar
declarations. It skips calls, volatile reads, assignments and increments.

For `DirtyList_Mark_1405C8D00`, retaining the handle transfer but reading
the slot flags directly took a 65-byte draft from 73.85% to exact.
The `direct` mode removes individual pointer transfers at member accesses.
Try both with `python tools/search_drafts.py --list build/drafts.txt --mode loads direct --linked`.

## Ordering reads after field stores

In `src/materialsystem/render_set_lights.cpp`, placing `_ReadBarrier()`
after the inverse radius store kept that store ahead of the squared radius
calculation and brought the 348-byte function from 89.66% to exact.
In `src/game/server/prop_constructor.cpp`, the second field write also
needed a barrier before the next dirty notification. These are compiler
ordering controls. They do not provide inter-thread synchronization.

Run `python tools/search_drafts.py --mode store-reads --list build/drafts.txt --linked`
to try individual sites and the combined set. Check the smallest working
subset before promotion. The 379-byte entity factory retained its match
with three of the four candidate barriers.

For typed searches, `--parse-jobs 1` restores serial parsing. With four
parser processes the 120-draft sample took 4.17 seconds versus 10.74
seconds serially, with identical scores and candidates. Both runs used
six compiler jobs and the `loads zeros direct` modes. For historical
comparisons, add `--history build/phase2/history.sqlite3` before archiving
the new results. The final totals count each address once across all
rounds and list exact candidates separately from improved drafts.

## Counted loops and short-circuit tests

With MSVC 19.13.26132.1 and the default flags, a zero-based `for` loop in
the hitbox name lookup scored 93% in the archived draft. Moving the same
increment to the end of a guarded `do/while` matched all 200 bytes. See
`src/game/client/c_entity_hitbox_name.cpp`. The positive set count check
already covers the empty case there.

Run `python tools/search_drafts.py --mode loops --list build/drafts.txt`
to try this change on braced loops. Keep the original test at entry and
after each increment. A callback may change the bound. The search skips
explicit `continue` statements because they would bypass the increment.
Check the expanded body for macros that transfer control before promotion.

In `src/game/server/ai/region_queries_large.cpp`, the two endpoint checks
in `CheckNavigationConnection_140F1D4C0` use short-circuit evaluation after
the actor checks. With `/fp:precise` the existing connectivity routine and
the 162-byte caller both match in the same translation unit.

## Shared render pool and scoped release

In `src/engine/render_jobs.cpp`, MSVC 19.13.26132.1 with the default
flags and `/GL /LTCG` specializes the private pool factory to 121 bytes
when its only caller passes a literal false. Keeping the target-presence
test in a local and passing that value on the missing-target branch
preserves both allocator paths. The factory then matches all 207 bytes.
The call still passes false on that branch.

With the draw job's explicit final context release, the 238-byte body
used RBX for the target and RSI for the context. Binding the context
to a scoped object and releasing it in its destructor gives the opposite
assignment and matches the restore order. Its lifetime must cover the
temporary pool release. Check both jobs and their private factory together
with `python tools/verify_match.py --check-only src/engine/render_jobs.cpp`.

## Capturing the AI obstacle radius

With the same compiler and `/fp:precise`, a 199-byte obstacle insertion
loaded the frame pointer before the first coordinate. Capturing the
radius from its volatile by-value parameter before the X bit copy and
placing a read barrier before the frame pointer load preserved the
radius load at `0x52` and put the coordinate at `0x5d`. A barrier alone
delayed the radius load to `0x61`. See `AddObstacle_140EFF920` in
`src/game/server/ai/ai_nav_mod_fpprecise_2.cpp`.

## Adjacent returns and vector loads

With MSVC 19.13.26132.1 and the default COFF flags, changing a serial
mismatch guard followed by an entity return into a serial equality check
followed by a null return moved the archived active-weapon draft from
32.37% to all 237 bytes. See `src/game/server/ai/take_active_weapon.cpp`.
The same change of return order after the virtual predicate in
`src/game/shared/weapon_pair_active_weight.cpp` took the draft from 53.68%
to all 95 bytes. Both functions use the same comparison as before.
`search_drafts.py --mode exits` tries one adjacent return pair at a time,
including pairs in private helpers. It negates the Boolean result so
unordered floating-point comparisons keep their original meaning.

With the same flags, the 3D and 4D handlers in
`src/game/client/c_rui_vector_commands.cpp` reached 44 and 54 bytes with
an independent next-cursor expression and component-wise copies. Loading
the components in field order left four bytes different in each handler.
Loading X first and the remaining components in reverse order, while
keeping stores in field order, matched both. Whole-vector assignment
instead produced 34 and 28 bytes.

### Simplifying register transfers and preserving evaluation order

With MSVC 19.13.26132.1 and the default flags plus `/d2SSAOptimizer-`,
the view target setup in `src/game/client/c_view_render_targets.cpp`
went from 98.62% to 581 exact bytes after removing three redundant
register transfers. Try `search_drafts.py --mode simplify` on drafts
containing pointer or index conversions. It tests individual changes
and small groups, since several transfers can affect one register choice.

With `/fp:precise` the initializer in `src/particles/sequence_initializer.cpp`
matched all 501 bytes when it saved the destination attribute pointer before
choosing a random value. Combining those operations in one assignment
produced 500 bytes. Removing both local pointer aliases also produced
500 bytes. Check the generated code before folding local variables.

### SIMD result stores and local vector references

With MSVC 19.13.26132.1 and `/fp:precise`, the two lifetime-based
output modifiers in `src/particles/curve_evaluators.cpp` each compile to
988 exact bytes. In a scratch copy, change the final `*outPtr = r;` to
`_mm_storeu_ps(outPtr->m128_f32, r);`. The store instruction remains
`movups`, but the clamp swaps XMM0 and XMM1 starting at +0x36f. Both
functions drop to 99.49% while the other six stay exact.

With the same compiler and `/fp:precise` plus `/GL` and `/LTCG`, both
instantiations of `WorldToLocalVector` in
`src/vphysics/physics_object_transforms.cpp` use a reference to a local
copy of the input. Replacing the two declarations with
`const Vector input = *in;` increases each body from 173 to 200 bytes.
The other four entry points stay exact. Reproduce either comparison with
`python tools/verify_match.py --check-only <scratch.cpp>`.

For a single annotated function, `tools/search_drafts.py --mode capture`
tries immediate lambdas with reference and value captures. The `inline`
mode tests a helper with the original and reversed parameter orders.
Check the resulting source for alias and lifetime assumptions before use.

## Guard order and scalar copies

Two comparisons with MSVC 14.13.26128 and the normal project flags
illustrate why identical source-level results can produce different code.
To reproduce either test, edit a scratch copy and run
`python tools/verify_match.py --check-only <scratch.cpp>`.

* In `src/game/server/combat_character_tether.cpp` with `/fp:precise`,
  the valid slot is the first arm and the warning is the `else` arm.
  Moving the warning into an initial `if (slot >= 2)` with an early return
  and leaving the valid path after it grows the function from 129 to
  132 bytes. The first difference is at +0x1d. The `branches` mode of
  `tools/search_drafts.py` tries both orders, including a guard before
  the final statements of a void function. Review any generated edits
  for scope and lifetime changes.
* In `src/game/client/c_panel_quad.cpp`, replace the two copies through
  `uBits` and the intervening color store with `v.color = 0xffffffff;`
  followed by `v.texCoord.u = coords[i].u;`. Both versions are 409 bytes.
  The direct assignment changes the instruction order at +0x115 and
  +0x119. The two small `std::memcpy` calls preserve the float bits and
  allow a load before the color store without type punning.

## Explicit zero lanes can change scalar register allocation

With MSVC 14.13.26128, wrapping a scalar SSE load or constructor in
`_mm_move_ss(_mm_setzero_ps(), value)` preserves its low float and zero upper lanes.
The compiler can still assign different registers. Both comparisons below used
the default verifier flags with `/fp:precise` and produced 145 bytes in both forms.

- In `src/engine/model_bounds.cpp`, which also removes `/fp:fast`, replacing the
  body of `ScalarLane` with `return value;` changes six bytes (XMM3 to XMM2).
- In `src/engine/box_max_radius.cpp`, passing `_mm_set_ss(sq)` directly to
  `_mm_sqrt_ss` changes 14 bytes with XMM2 and XMM3 exchanged.

Run `python tools/verify_match.py --check-only` on copies with each change.
The original sources match exactly. The `lanes` mode in `tools/search_drafts.py`
tries single sites, all sites together, and pairs for bodies with 3–8 sites.

## Staging a float sum can change register selection

With MSVC 14.13.26128 and the default verifier flags plus `/fp:precise` and
removal of `/fp:fast`, the two statements computing `horizontal` in
`src/game/server/ai/probe_current_waypoint.cpp` produce an exact 256-byte
function. Replacing them with `const float horizontal = dx * dx + dy * dy;`
in the original draft left eight bytes different. Keeping the final binding
const also works if a separate accumulator performs the addition first.
The `sums` mode in `tools/search_drafts.py` uses the syntax tree to keep
addition order and right-hand grouping intact.

## Scalar loads can change registers without changing code size

MSVC 14.13.26128 produced exact functions with explicit scalar lane
operations. Each control below kept the same function size. To reproduce,
make the indicated change on a copy and run
`python tools/verify_match.py --check-only <copy.cpp>`.

| Source and flag changes from defaults | Control edit | Result |
| --- | --- | --- |
| `src/game/client/c_sequence_ground_speed.cpp`, remove `/fp:fast` | Read `movement.x` and `movement.y` directly, dropping both `_mm_cvtss_f32(_mm_set_ss(...))` wrappers | 10 of 221 bytes differ |
| `src/game/server/ai/node_filter_distance.cpp`, LTCG with `/fp:precise` | Replace the explicit zeroed X load with `self->origin.x` in both branches | 12 of 131 bytes differ |
| `src/game/client/c_viewport_scale.cpp`, defaults | Feed each `_mm_cvtsi32_si128` result directly to `_mm_cvtepi32_ps` for width and height | 33 of 156 bytes differ |
| `src/game/client/c_viewport_projection.cpp`, `/fp:precise` | Use plain `y` twice in the matrix initializer | 74.74% of 289 bytes match |

Try `components` in `tools/search_drafts.py` for adjacent or repeated float
field reads and repeated local reads. Use `lanes` for the packed integer
conversion case. Separately, dropping only `alignas(16)` from the viewport
matrix changes two stores from `movaps` to `movups` at +0xb2 and +0xe1.

## Pointer placement in a shared loop helper

With MSVC 14.13.26128 and `/d2SSAOptimizer-` added to the default flags,
removing `vm = PointerOps::ThroughSimd(vm);` from the start of `GetTotal`
in `src/game/client/c_team_totals.cpp` changes register selection across
the unrolled loop. The outer counter moves from R9D to R11D. Each of the
three instantiations still occupies 728 bytes, with 63 bytes different.
Using `ThroughCarry` on that pointer alone also leaves the differences.

To reproduce, remove the assignment on a scratch copy and run
`python tools/auto_perm.py <copy.cpp> --helper-pointers`. The search uses
libclang to find local loop helpers, including function templates, and
tests the parameter transfer once per helper for all annotated callers.
The SIMD variant restores all 2,184 bytes. Use the normal verification
and reference checks on the complete file before promoting a result.

## Zero stores in a shared trace

MSVC 14.13.26128 chooses different stores for the same four zero bytes
at offset 0x50 in `ServerTrace::Trace`. Both forms preserve the layout.
In a scratch copy of `src/game/server/mark_entities_as_touching.cpp`
with the default flags, replacing `trace.valueBits = 0;` with
`trace.value = 0.0f;` changes the function from 402 to 407 bytes. The
first differing instruction is at +0x57. In `entity_ground_trace.cpp`
with its existing `/fp:precise` flag, replacing `tr.value = 0.0f;` with
`tr.valueBits = 0;` changes 174 to 173 bytes, starting at +0x26.

Keep the shared header beside both scratch copies and run
`python tools/verify_match.py --check-only <touch.cpp> <ground.cpp>`.
Changing the type of the literal alone still converts it to the type
of the destination. Use the intended union member for each write.

## Half-texel divisions and two-float stores

With MSVC 14.13.26128 and the file's `/fp:strict` flag,
`src/materialsystem/draw_with_texel_size.cpp` matches all 634 bytes.
In a scratch copy, replace the three lines defining `width`, defining
`horizontal` and subtracting it from `x` with the single statement
`x -= 0.5f / p->texture->methods->Width(p->texture);`. The body stays
634 bytes long, but five bytes differ starting at +0x144. Folding just
the height calculation leaves all bytes exact. Folding both gives the
same five differences as folding width alone.

In a fresh copy, change the type of `Constants::scale` from `u64` to
`Pair` and replace the eight-byte `memcpy` with `data->scale = scale;`.
The body shrinks to 614 bytes and the stack offsets change in the
prologue. Run `python tools/verify_match.py --check-only <scratch.cpp>`
after each edit. Keep the later texture queries in place in all cases.

## Stack alignment in the BSP writer

With MSVC 14.13.26128 and the existing LTCG settings in
`src/engine/bsp_write.cpp`, the 2,588-byte writer stores the first
16 bytes of the local archive buffer with `movdqa` at +0x81e.
Remove `alignas(16)` from `Buffer buffer;` in a scratch copy and
the store becomes `movdqu`. The size stays the same and one byte
differs. Aligning the local header alone leaves that difference.
Aligning the buffer alone or both locals restores the exact match.
Keep the shared structure layouts unchanged.

For unclaimed drafts, `tools/search_drafts.py --mode alignment`
tests local arrays and records individually and together. Include
`--linked` for LTCG inputs and raise `--max-size` for larger functions.
Check the final translation unit with `tools/verify_match.py --check-only`
and the usual relocation and reference audits.

## Loop counters and saved registers

With MSVC 19.13.26132.1 on x64, a counter can affect the registers
allocated to unrelated values in the same loop. Two examples use the
project COFF flags with `/fp:precise`.

* In `src/particles/curve_evaluators.cpp`, removing the counter transfer
  just before `CurveScratch` swaps R12 and R13 for the initial stream and
  wrap flag. Each life-scaled initial-value evaluator stays at 1,023 bytes
  and differs at six bytes. Moving the wrap declaration alone did not
  fix the swap. Staging the 32-bit counter after advancing the lifetime
  stream matches both operations. The other eight specializations keep
  their original loop.
* In `src/vgui/surface_tiles.cpp`, the unit removes `/fp:fast`.
  With `pairs = PointerOps::ThroughCarry(pairs)` followed by
  `s64 left = count`, each 431-byte body has eight differing bytes.
  Keeping the pointer untouched and initializing the widened countdown
  with `WideOps::ThroughCarry<s64>(count)` fixes both functions. Keeping
  the pointer transfer while staging the count did not have that effect.

`tools/search_drafts.py --mode counters` tests the initialization of a
counter copied from an integer parameter and statement boundaries inside
braced loops. It also considers internal helpers used by a single draft.
Recheck all specializations after applying a change to a shared template.

## Adding a finding

Record the compiler version, complete flag delta, smallest source change, comparison case, emitted size or instruction difference, and a reproducible command or verified source path. Include counterexamples when a change has no effect. Keep probe results separate from observations on a single function.
