/* r5apex.exe Decomp — Block Map 2.0 (60fps Flat Modern Canvas2D Dashboard) */

(() => {
  "use strict";

  const SUBSYS_DISPLAY = {
    engine_core:        "Engine",
    network:            "Networking",
    files_and_rpak:     "Filesystem & RPak",
    rendering:          "Renderer",
    vgui_and_input:     "UI & Input (VGUI)",
    physics:            "Physics",
    client_entities:    "Client",
    animation:          "Animation",
    hud_and_rui:        "HUD & RUI",
    weapons_and_combat: "Weapons & Combat",
    particles:          "Particles & FX",
    server_and_world:   "Server",
    ai_and_nav:         "AI & NavMesh",
    audio_and_miles:    "Audio (Miles)",
    squirrel_vm:        "Squirrel VM",
    origin_sdk:         "Origin SDK",
    thirdparty_libs:    "Third-Party Libs",
    crt_and_runtime:    "MSVC CRT",
    startup_and_filler: "Startup & Stubs",
  };

  const SIZE_TIERS = [
    { id: "tier_20k", name: "20 KB+ (Giants)", min: 20000, max: Infinity },
    { id: "tier_6k",  name: "6 KB – 20 KB",    min: 6000,  max: 20000 },
    { id: "tier_3k",  name: "3 KB – 6 KB",     min: 3000,  max: 6000 },
    { id: "tier_1k",  name: "1 KB – 3 KB",     min: 1000,  max: 3000 },
    { id: "tier_400", name: "400 B – 1 KB",    min: 400,   max: 1000 },
    { id: "tier_sm",  name: "< 400 B",         min: 0,     max: 400 },
  ];

  const STATUS_META = [
    { code: 2, key: "cleaned",   label: "Cleaned up",      sub: "readable byte-matched", color: "#22c55e", counted: true },
    { code: 1, key: "matched",   label: "Raw matched",     sub: "needs cleanup",         color: "#38bdf8", counted: true },
    { code: 0, key: "unmatched", label: "Not matched yet", sub: "remaining game code",   color: "#2e394a", counted: true },
    { code: 3, key: "library",   label: "Library & stubs", sub: "excluded by default",   color: "#a855f7", counted: false },
    { code: 4, key: "sdk",       label: "CRT & SDK",       sub: "excluded by default",   color: "#fb923c", counted: false },
  ];

  const STATUS_COLOR = {
    0: "#2b3646",
    1: "#38bdf8",
    2: "#22c55e",
    3: "#a855f7",
    4: "#fb923c",
  };

  const STATUS_NAME = {
    0: "Not matched yet",
    1: "Matched (raw C++)",
    2: "Cleaned up (100%)",
    3: "Library & stubs",
    4: "CRT & SDK",
  };

  const SYM_COLOR = {
    sdk_export: "#22d3ee",
    rtti:       "#60a5fa",
    crt:        "#a855f7",
    iat:        "#fb923c",
    auto:       "#263040",
  };

  const WIP_COLOR = "#f59e0b";
  const REPO_URL = "https://github.com/Project-Skyhook/r5apex-decomp";
  const IS_LOCAL_SERVER =
    location.hostname === "127.0.0.1" ||
    location.hostname === "localhost" ||
    location.hostname === "[::1]";

  const state = {
    data: null,
    report: null,
    imgBase: 0x140000000n,
    mode: "matched",
    layout: "subsystem",     // "subsystem" | "sizetier" | "memory"
    filter: "all",
    focusGroupKey: null,     // null or group key string (e.g. "sub:6" or "tier_20k")
    focusRemaining: false,
    glowWip: true,
    showNonGame: false,
    zoom: 1.0,
    panX: 0,
    panY: 0,
    isDragging: false,
    dragStartX: 0,
    dragStartY: 0,
    dragOriginPanX: 0,
    dragOriginPanY: 0,
    movedDuringDrag: false,

    mapWidth: 0,
    mapHeight: 0,
    groupBoxes: [],
    hoveredFunc: null,
    hoveredGroup: null,
    selectedFunc: null,
    highlightedRva: null,
    highlightUntil: 0,
  };

  const el = {
    canvas: document.getElementById("treemap-canvas"),
    viewport: document.getElementById("canvas-viewport"),
    loading: document.getElementById("loading-overlay"),
    tooltip: document.getElementById("tooltip"),
    sidebar: document.getElementById("sidebar"),
    sidebarToggle: document.getElementById("sidebar-toggle"),
    hudCodePct: document.getElementById("hud-code-pct"),
    hudFuncPct: document.getElementById("hud-func-pct"),
    topProgress: document.getElementById("top-progress"),
    chkFocus: document.getElementById("chk-focus"),
    chkWip: document.getElementById("chk-wip"),
    chkNonGame: document.getElementById("chk-nongame"),
    filterSelect: document.getElementById("filter-select"),
    zoomSlider: document.getElementById("zoom-slider"),
    fitBtn: document.getElementById("fit-btn"),
    backBtn: document.getElementById("back-btn"),
    refreshBtn: document.getElementById("refresh-btn"),
    verifyBtn: document.getElementById("verify-btn"),
    searchInput: document.getElementById("search-input"),
    searchResults: document.getElementById("search-results"),
    focusBanner: document.getElementById("focus-banner"),
    focusBannerTitle: document.getElementById("focus-banner-title"),
    focusBannerStats: document.getElementById("focus-banner-stats"),
    focusBackBtn: document.getElementById("focus-back-btn"),
    sidebarModeTitle: document.getElementById("sidebar-mode-title"),
    updatedLabel: document.getElementById("updated-label"),
    headlineCodePct: document.getElementById("headline-code-pct"),
    headlineCodeAllPct: document.getElementById("headline-code-all-pct"),
    headlineCodeCaption: document.getElementById("headline-code-caption"),
    headlineFuncPct: document.getElementById("headline-func-pct"),
    headlineFuncAllPct: document.getElementById("headline-func-all-pct"),
    headlineFuncCaption: document.getElementById("headline-func-caption"),
    stackedBar: document.getElementById("stacked-bar"),
    legendList: document.getElementById("legend-list"),
    metaBinary: document.getElementById("meta-binary"),
    metaExpectedCc: document.getElementById("meta-expected-cc"),
    metaActiveCc: document.getElementById("meta-active-cc"),
    inspector: document.getElementById("inspector"),
    inspClose: document.getElementById("insp-close"),
    inspName: document.getElementById("insp-name"),
    inspAddr: document.getElementById("insp-addr"),
    inspPills: document.getElementById("insp-pills"),
    inspStub: document.getElementById("insp-stub"),
    copyStubBtn: document.getElementById("copy-stub-btn"),
    inspStringsWrap: document.getElementById("insp-strings-wrap"),
    inspStrings: document.getElementById("insp-strings"),
    inspDisasm: document.getElementById("insp-disasm"),
    inspDisasmCount: document.getElementById("insp-disasm-count"),
    ovForm: document.getElementById("override-form"),
    ovName: document.getElementById("ov-name"),
    ovSubsys: document.getElementById("ov-subsys"),
    ovStatus: document.getElementById("ov-status"),
    ovMsg: document.getElementById("ov-msg"),
    helpBtn: document.getElementById("help-btn"),
    helpModal: document.getElementById("help-modal"),
    helpClose: document.getElementById("help-close"),
    toast: document.getElementById("toast"),
  };

  const ctx = el.canvas.getContext("2d", { alpha: false });

  function fmtInt(n) {
    return n.toLocaleString("en-US");
  }

  function fmtBytes(b) {
    if (b >= 1048576) return (b / 1048576).toFixed(2) + " MB";
    if (b >= 1024) return (b / 1024).toFixed(1) + " KB";
    return b + " B";
  }

  function vaHex(rva) {
    return "0x" + (state.imgBase + BigInt(rva)).toString(16);
  }

  function subName(sub) {
    return SUBSYS_DISPLAY[sub.id] || sub.name;
  }

  function funcName(row) {
    if (row[4]) return row[4];
    return "sub_" + (state.imgBase + BigInt(row[0])).toString(16);
  }

  function shortTileLabel(row) {
    const raw = row[4];
    if (raw) {
      if (raw.includes("::")) {
        const parts = raw.split("::");
        return { top: parts[0], bottom: parts.slice(1).join("::") };
      }
      if (raw.includes("__")) {
        const idx = raw.indexOf("__");
        return { top: raw.slice(0, idx), bottom: raw.slice(idx + 2) };
      }
      const us = raw.indexOf("_");
      if (us > 1 && us < 14 && !raw.startsWith("sub_")) {
        return { top: raw.slice(0, us), bottom: raw.slice(us + 1) };
      }
      return { top: raw, bottom: "" };
    }
    if (row[5]) {
      const base = row[5].split("/").pop().replace(/\.(cpp|c|h)$/i, "");
      return { top: base, bottom: vaHex(row[0]) };
    }
    return { top: vaHex(row[0]), bottom: "" };
  }

  function classifySymbolKind(row) {
    const nm = row[4];
    if (!nm) return "auto";
    if (nm.startsWith("__imp_")) return "iat";
    if (nm.startsWith("dynamic_initializer_") || nm.startsWith("dynamic_atexit_")) return "crt";
    if (nm.includes("::vfunc_") || nm.startsWith("shared_vfunc_")) return "rtti";
    return "sdk_export";
  }

  const bands = [
    ["Cleaned exact", STATUS_COLOR[2]], ["Raw exact", STATUS_COLOR[1]],
    ["Draft ≥99%", "#facc45"], ["Draft 95–<99%", "#fb923c"],
    ["Draft 80–<95%", "#b47348"], ["Draft <80%", "#e05c63"],
    ["No compiled draft", "#303c4d"], ["Lib / SDK", STATUS_COLOR[3]],
  ];

  const draftMode = () => ["coverage", "remaining", "activity"].includes(state.mode);

  function draft(row) {
    const entry = row[3] === 0 && state.report && state.report.drafts[row[0]];
    return entry && entry.target === row[1] ? entry : null;
  }

  function band(row) {
    if (row[3]) return row[3] > 2 ? 7 : 2 - row[3];
    const d = draft(row);
    return !d ? 6 : d.pct >= 99 ? 2 : d.pct >= 95 ? 3 : d.pct >= 80 ? 4 : 5;
  }

  function isNearWip(row) {
    if (row[3] !== 0) return false;
    const d = draft(row);
    return Boolean(d && d.pct >= 95);
  }

  function tileStyle(row) {
    if (state.mode === "symbols") {
      const k = classifySymbolKind(row);
      const isUnnamed = k === "auto";
      return {
        color: SYM_COLOR[k],
        alpha: state.focusRemaining ? (isUnnamed ? 0.95 : 0.16) : (isUnnamed ? 0.85 : 0.84),
        accent: !isUnnamed && !state.focusRemaining ? SYM_COLOR[k] : null,
        wipPct: 0,
      };
    }
    if (draftMode()) {
      const b = band(row);
      const d = draft(row);
      const dimmed = state.focusRemaining && b < 2;
      return {
        color: bands[b][1],
        alpha: dimmed ? 0.16 : (b === 6 ? 0.72 : 0.88),
        accent: b === 2 || b === 3 ? bands[b][1] : null,
        wipPct: d ? d.pct : 0,
      };
    }

    const st = row[3];
    if (st === 2) {
      return {
        color: STATUS_COLOR[2],
        alpha: state.focusRemaining ? 0.14 : 0.80,
        accent: state.focusRemaining ? null : "#4ade80",
        wipPct: 0,
      };
    }
    if (st === 1) {
      return {
        color: STATUS_COLOR[1],
        alpha: state.focusRemaining ? 0.18 : 0.84,
        accent: state.focusRemaining ? null : "#7dd3fc",
        wipPct: 0,
      };
    }
    if (st === 3 || st === 4) {
      return {
        color: STATUS_COLOR[st],
        alpha: state.focusRemaining ? 0.14 : 0.56,
        accent: null,
        wipPct: 0,
      };
    }
    // Unmatched game code
    const d = draft(row);
    if (state.glowWip && d && d.pct >= 95) {
      return {
        color: WIP_COLOR,
        alpha: 0.86,
        accent: "#fbbf24",
        wipPct: d.pct,
      };
    }
    const sz = row[1];
    const base = sz >= 4096 ? "#364459" : sz >= 1024 ? "#2e3a4c" : sz >= 256 ? "#273142" : "#212a38";
    return {
      color: base,
      alpha: state.focusRemaining ? 1.0 : 0.92,
      accent: null,
      wipPct: 0,
    };
  }

  function tileColor(row) {
    return tileStyle(row).color;
  }

  function matchesFilter(row) {
    const f = state.filter;
    const st = row[3];
    if (state.mode === "remaining" && st !== 0) return false;
    if (state.mode === "activity" && !draft(row)) return false;

    // Hide non-game (library/SDK) unless explicitly toggled on or filtered to them
    const wantsNonGame = state.showNonGame || f === "library" || f === "sdk" || f === "band7" || f === "sym:crt" || f === "sym:iat";
    if (!wantsNonGame && (st === 3 || st === 4)) return false;

    if (f.startsWith("sym:")) return classifySymbolKind(row) === f.slice(4);
    if (f.startsWith("band")) return band(row) === Number(f.slice(4));
    if (f === "all") return true;
    if (f === "game") return st === 0 || st === 1 || st === 2;
    if (f === "unmatched") return st === 0;
    if (f === "matched") return st === 1;
    if (f === "cleaned") return st === 2;
    if (f === "library") return st === 3;
    if (f === "sdk") return st === 4;
    if (f === "named") return Boolean(row[4]);
    return true;
  }

  function showToast(msg, ms = 2600) {
    el.toast.textContent = msg;
    el.toast.classList.remove("hidden");
    clearTimeout(showToast._t);
    showToast._t = setTimeout(() => el.toast.classList.add("hidden"), ms);
  }

  function roundRectPath(x, y, w, h, r) {
    const rad = Math.min(r, w * 0.5, h * 0.5);
    if (rad <= 0.4) {
      ctx.beginPath();
      ctx.rect(x, y, w, h);
      return;
    }
    ctx.beginPath();
    ctx.moveTo(x + rad, y);
    ctx.arcTo(x + w, y, x + w, y + h, rad);
    ctx.arcTo(x + w, y + h, x, y + h, rad);
    ctx.arcTo(x, y + h, x, y, rad);
    ctx.arcTo(x, y, x + w, y, rad);
    ctx.closePath();
  }

  // ---- Squarified Treemap ----
  function squarify(items, x, y, w, h, getWeight) {
    const out = [];
    if (!items.length || w <= 0.5 || h <= 0.5) return out;

    let total = 0;
    for (let i = 0; i < items.length; i++) total += getWeight(items[i]);
    if (total <= 0) return out;

    const scale = (w * h) / total;
    const areas = new Float64Array(items.length);
    for (let i = 0; i < items.length; i++) areas[i] = getWeight(items[i]) * scale;

    let rx = x, ry = y, rw = w, rh = h;
    let idx = 0;
    const n = items.length;

    while (idx < n) {
      const horiz = rw >= rh;
      const side = horiz ? rh : rw;
      if (side <= 0.01) break;
      const side2 = side * side;

      let rowSum = areas[idx];
      let rowMin = areas[idx];
      let rowMax = areas[idx];
      let bestWorst = Math.max((side2 * rowMax) / (rowSum * rowSum), (rowSum * rowSum) / (side2 * rowMin));
      let end = idx + 1;

      while (end < n) {
        const a = areas[end];
        const newSum = rowSum + a;
        const newMin = a < rowMin ? a : rowMin;
        const newMax = a > rowMax ? a : rowMax;
        const newWorst = Math.max((side2 * newMax) / (newSum * newSum), (newSum * newSum) / (side2 * newMin));
        if (newWorst <= bestWorst) {
          rowSum = newSum;
          rowMin = newMin;
          rowMax = newMax;
          bestWorst = newWorst;
          end++;
        } else {
          break;
        }
      }

      const thickness = rowSum / side;
      let cursor = horiz ? ry : rx;
      for (let k = idx; k < end; k++) {
        const len = areas[k] / thickness;
        if (horiz) {
          out.push({ item: items[k], x: rx, y: cursor, w: thickness, h: len });
        } else {
          out.push({ item: items[k], x: cursor, y: ry, w: len, h: thickness });
        }
        cursor += len;
      }

      if (horiz) {
        rx += thickness;
        rw -= thickness;
      } else {
        ry += thickness;
        rh -= thickness;
      }
      idx = end;
    }

    return out;
  }

  function computeGroupStats(list, sub) {
    let bytes = 0, matchedBytes = 0, gameBytes = 0, namedCount = 0;
    for (let i = 0; i < list.length; i++) {
      const r = list[i];
      bytes += r[1];
      if (r[4]) namedCount++;
      if (r[3] === 0 || r[3] === 1 || r[3] === 2) {
        gameBytes += r[1];
        if (r[3] === 1 || r[3] === 2) matchedBytes += r[1];
      }
    }
    const isNonGame = sub && sub.priority === "low";
    const pct = state.mode === "symbols"
      ? (namedCount / Math.max(1, list.length)) * 100
      : isNonGame
        ? 100
        : (matchedBytes / Math.max(1, gameBytes || bytes)) * 100;
    return { bytes, matchedBytes, gameBytes, pct, isNonGame };
  }

  // ---- Build Layout ----
  function computeLayout() {
    if (!state.data) return;
    const rect = el.viewport.getBoundingClientRect();
    const W = Math.max(300, Math.floor(rect.width));
    const H = Math.max(300, Math.floor(rect.height));
    state.mapWidth = W;
    state.mapHeight = H;

    const dpr = Math.min(window.devicePixelRatio || 1, 2);
    el.canvas.width = Math.floor(W * dpr);
    el.canvas.height = Math.floor(H * dpr);
    ctx.setTransform(dpr, 0, 0, dpr, 0, 0);

    const subs = state.data.subsystems;
    const allFuncs = state.data.functions;
    const activeGroups = [];

    if (state.layout === "sizetier") {
      const buckets = SIZE_TIERS.map(() => []);
      for (let i = 0; i < allFuncs.length; i++) {
        const row = allFuncs[i];
        if (!matchesFilter(row)) continue;
        const sz = row[1];
        for (let t = 0; t < SIZE_TIERS.length; t++) {
          if (sz >= SIZE_TIERS[t].min && sz < SIZE_TIERS[t].max) {
            if (state.focusGroupKey === null || state.focusGroupKey === SIZE_TIERS[t].id) {
              buckets[t].push(row);
            }
            break;
          }
        }
      }
      for (let t = 0; t < SIZE_TIERS.length; t++) {
        const list = buckets[t];
        if (!list.length) continue;
        list.sort((a, b) => b[1] - a[1]);
        const st = computeGroupStats(list, null);
        activeGroups.push({
          key: SIZE_TIERS[t].id,
          subIdx: null,
          sub: null,
          label: SIZE_TIERS[t].name,
          description: `Functions sized ${SIZE_TIERS[t].name}`,
          list,
          bytes: st.bytes,
          pct: st.pct,
          isNonGame: false,
          minRva: list[0][0],
        });
      }
      // Keep largest tier first
    } else {
      const buckets = Array.from({ length: subs.length }, () => []);
      for (let i = 0; i < allFuncs.length; i++) {
        const row = allFuncs[i];
        const key = "sub:" + row[2];
        if (state.focusGroupKey !== null && state.focusGroupKey !== key) continue;
        if (!matchesFilter(row)) continue;
        buckets[row[2]].push(row);
      }
      for (let sIdx = 0; sIdx < subs.length; sIdx++) {
        const list = buckets[sIdx];
        if (!list.length) continue;
        if (state.layout === "memory") {
          list.sort((a, b) => a[0] - b[0]); // true .text VA order!
        } else {
          list.sort((a, b) => b[1] - a[1]); // largest first for clean squarification
        }
        const st = computeGroupStats(list, subs[sIdx]);
        let minRva = Infinity;
        for (let i = 0; i < list.length; i++) if (list[i][0] < minRva) minRva = list[i][0];
        activeGroups.push({
          key: "sub:" + sIdx,
          subIdx: sIdx,
          sub: subs[sIdx],
          label: state.layout === "memory" ? `${vaHex(minRva)} · ${subName(subs[sIdx])}` : subName(subs[sIdx]),
          description: subs[sIdx].description,
          list,
          bytes: st.bytes,
          pct: st.pct,
          isNonGame: st.isNonGame,
          minRva,
        });
      }
      if (state.layout === "memory") {
        activeGroups.sort((a, b) => a.minRva - b.minRva);
      } else {
        activeGroups.sort((a, b) => b.bytes - a.bytes);
      }
    }

    const pad = 6;
    let outer;
    if (state.layout === "memory" && state.focusGroupKey === null && activeGroups.length > 1) {
      // Horizontal address-ordered strips
      const totalB = activeGroups.reduce((s, g) => s + g.bytes, 0) || 1;
      const availH = H - pad * 2;
      outer = [];
      let cy = pad;
      for (let i = 0; i < activeGroups.length; i++) {
        const g = activeGroups[i];
        const minH = Math.min(28, availH / activeGroups.length);
        const gh = i === activeGroups.length - 1 ? Math.max(minH, pad + availH - cy) : Math.max(minH, (g.bytes / totalB) * availH);
        if (cy >= pad + availH - 2) break;
        outer.push({ item: g, x: pad, y: cy, w: W - pad * 2, h: Math.min(gh, pad + availH - cy) });
        cy += gh;
      }
    } else {
      outer = squarify(activeGroups, pad, pad, W - pad * 2, H - pad * 2, (g) => g.bytes);
    }

    const groupGap = 6;
    const headerH = 25;
    const built = [];

    for (const gRect of outer) {
      const gx = gRect.x + groupGap * 0.5;
      const gy = gRect.y + groupGap * 0.5;
      const gw = Math.max(1, gRect.w - groupGap);
      const gh = Math.max(1, gRect.h - groupGap);
      const showHeader = gh > 34 && gw > 60;
      const effHeader = showHeader ? headerH : 0;
      const bodyX = gx + 3;
      const bodyY = gy + effHeader + 3;
      const bodyW = Math.max(1, gw - 6);
      const bodyH = Math.max(1, gh - effHeader - 6);

      const fnRects = squarify(gRect.item.list, bodyX, bodyY, bodyW, bodyH, (r) => r[1]);
      built.push({
        key: gRect.item.key,
        subIdx: gRect.item.subIdx,
        sub: gRect.item.sub,
        label: gRect.item.label,
        description: gRect.item.description,
        bytes: gRect.item.bytes,
        pct: gRect.item.pct,
        isNonGame: gRect.item.isNonGame,
        x: gx,
        y: gy,
        w: gw,
        h: gh,
        headerH: effHeader,
        funcs: fnRects,
      });
    }

    state.groupBoxes = built;
    render();
  }

  // ---- Canvas Render (Crisp Flat Modern Blocks) ----
  function render() {
    const W = state.mapWidth;
    const H = state.mapHeight;
    if (!W || !H) return;

    ctx.save();
    ctx.fillStyle = "#080c12";
    ctx.fillRect(0, 0, W, H);

    ctx.translate(state.panX, state.panY);
    ctx.scale(state.zoom, state.zoom);

    const invZoom = 1 / state.zoom;
    const viewX0 = -state.panX * invZoom;
    const viewY0 = -state.panY * invZoom;
    const viewX1 = viewX0 + W * invZoom;
    const viewY1 = viewY0 + H * invZoom;

    const now = performance.now();
    let highlightedRect = null;
    const groupRadius = 7 * invZoom;

    for (let gi = 0; gi < state.groupBoxes.length; gi++) {
      const g = state.groupBoxes[gi];
      if (g.x + g.w < viewX0 || g.x > viewX1 || g.y + g.h < viewY0 || g.y > viewY1) continue;

      const isHoverHeader = state.hoveredGroup === g;

      // Rounded elevated group container
      roundRectPath(g.x, g.y, g.w, g.h, groupRadius);
      ctx.fillStyle = "#111722";
      ctx.fill();
      ctx.strokeStyle = isHoverHeader ? "#3b82f6" : "#1f2a3a";
      ctx.lineWidth = (isHoverHeader ? 1.4 : 1) * invZoom;
      ctx.stroke();

      // Group header bar
      if (g.headerH > 0) {
        const sw = g.w * state.zoom;
        if (sw > 46) {
          ctx.save();
          ctx.beginPath();
          ctx.rect(g.x + 1 * invZoom, g.y + 1 * invZoom, g.w - 2 * invZoom, g.headerH);
          ctx.clip();

          if (isHoverHeader) {
            ctx.fillStyle = "#182233";
            ctx.fillRect(g.x + 1 * invZoom, g.y + 1 * invZoom, g.w - 2 * invZoom, g.headerH - 2 * invZoom);
          }

          const fontScale = Math.min(1, 1 / Math.sqrt(state.zoom));
          const fs = Math.max(9.5, 11.5 * fontScale);
          const ty = g.y + g.headerH * 0.48;
          const pctText = draftMode() ? `${fmtInt(g.funcs.length)}` : `${Math.round(g.pct)}%`;

          ctx.font = `600 ${fs}px ui-monospace, SFMono-Regular, Consolas, monospace`;
          const pctW = ctx.measureText(pctText).width;
          const showPct = g.w > pctW + 44 * invZoom;

          ctx.textBaseline = "middle";
          ctx.font = `600 ${fs}px -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif`;
          ctx.fillStyle = "#e6edf3";
          const maxLabelW = showPct ? g.w - pctW - 20 * invZoom : g.w - 14 * invZoom;
          ctx.fillText(g.label, g.x + 8 * invZoom, ty, Math.max(10, maxLabelW));

          if (showPct) {
            ctx.font = `600 ${fs}px ui-monospace, SFMono-Regular, Consolas, monospace`;
            ctx.fillStyle = state.mode === "symbols" ? "#22d3ee" : (g.isNonGame ? "#9aa7b8" : "#4ade80");
            ctx.fillText(pctText, g.x + g.w - pctW - 8 * invZoom, ty);
          }

          // Clean 2px progress track under header
          const trackY = g.y + g.headerH - 2 * invZoom;
          const trackX = g.x + 7 * invZoom;
          const trackW = Math.max(0, g.w - 14 * invZoom);
          ctx.fillStyle = "#1e293b";
          ctx.fillRect(trackX, trackY, trackW, 1.8 * invZoom);
          ctx.fillStyle = state.mode === "symbols" ? "#22d3ee" : (g.isNonGame ? "#a855f7" : "#22c55e");
          ctx.globalAlpha = g.isNonGame && state.mode !== "symbols" ? 0.55 : 0.88;
          ctx.fillRect(trackX, trackY, trackW * Math.min(1, Math.max(0, g.pct / 100)), 1.8 * invZoom);
          ctx.globalAlpha = 1;
          ctx.restore();
        }
      }

      // Draw flat modern function tiles inside group
      const funcs = g.funcs;
      for (let fi = 0; fi < funcs.length; fi++) {
        const fr = funcs[fi];
        if (fr.x + fr.w < viewX0 || fr.x > viewX1 || fr.y + fr.h < viewY0 || fr.y > viewY1) continue;

        const row = fr.item;
        const sty = tileStyle(row);
        const sw = fr.w * state.zoom;
        const sh = fr.h * state.zoom;

        if (sw < 6 || sh < 6) {
          // Tiny tiles: clean borderless mosaic (zero muddy dark borders)
          const tinyPad = (sw >= 3 && sh >= 3) ? 0.35 * invZoom : 0;
          ctx.fillStyle = sty.color;
          ctx.globalAlpha = sty.alpha;
          ctx.fillRect(
            fr.x + tinyPad,
            fr.y + tinyPad,
            Math.max(0.5 * invZoom, fr.w - tinyPad * 2),
            Math.max(0.5 * invZoom, fr.h - tinyPad * 2)
          );
          ctx.globalAlpha = 1;
        } else {
          // Medium & large tiles: flat rounded tile + hairline border + accents
          const isLarge = sw >= 18 && sh >= 18;
          const pad = (isLarge ? 1.25 : 0.75) * invZoom;
          const rx = fr.x + pad;
          const ry = fr.y + pad;
          const rw = Math.max(1 * invZoom, fr.w - pad * 2);
          const rh = Math.max(1 * invZoom, fr.h - pad * 2);
          const rad = (isLarge ? 3.5 : 1.8) * invZoom;

          roundRectPath(rx, ry, rw, rh, rad);
          ctx.fillStyle = sty.color;
          ctx.globalAlpha = sty.alpha;
          ctx.fill();
          ctx.globalAlpha = 1;

          // Left status accent bar & WIP mini progress bar (clipped to tile)
          if (isLarge && (sty.accent || sty.wipPct > 0 || (sw >= 72 && sh >= 26))) {
            ctx.save();
            roundRectPath(rx, ry, rw, rh, rad);
            ctx.clip();

            if (sty.accent && sw >= 42 && sh >= 22) {
              ctx.fillStyle = sty.accent;
              ctx.fillRect(rx, ry, 2.8 * invZoom, rh);
            }

            if (sty.wipPct > 0 && sw >= 54 && sh >= 32) {
              const barH = 2.8 * invZoom;
              const barY = ry + rh - 5 * invZoom;
              const barX = rx + 6 * invZoom;
              const barW = Math.max(0, rw - 12 * invZoom);
              ctx.fillStyle = "rgba(0, 0, 0, 0.35)";
              ctx.fillRect(barX, barY, barW, barH);
              ctx.fillStyle = "rgba(255, 255, 255, 0.88)";
              ctx.fillRect(barX, barY, barW * (sty.wipPct / 100), barH);
            }

            // Readable 2-line label on large blocks
            if (sw >= 72 && sh >= 26) {
              const lbl = shortTileLabel(row);
              const sizeTxt = fmtBytes(row[1]);
              const textX = rx + (sty.accent ? 7 : 5) * invZoom;
              const maxTW = Math.max(10 * invZoom, rw - (sty.accent ? 12 : 10) * invZoom);
              const fs = 11.5 * invZoom;

              ctx.textBaseline = "top";
              ctx.fillStyle = "#f8fafc";
              ctx.font = `600 ${fs}px -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif`;
              ctx.fillText(lbl.top, textX, ry + 4 * invZoom, maxTW);

              if (sh >= 42 && lbl.bottom) {
                ctx.fillStyle = "rgba(241, 245, 249, 0.84)";
                ctx.font = `500 ${10.5 * invZoom}px ui-monospace, SFMono-Regular, Consolas, monospace`;
                ctx.fillText(lbl.bottom, textX, ry + 18.5 * invZoom, maxTW);
                if (sh >= 58) {
                  ctx.fillStyle = "rgba(226, 232, 240, 0.68)";
                  ctx.fillText(sizeTxt, textX, ry + 32.5 * invZoom, maxTW);
                }
              } else if (sh >= 36) {
                ctx.fillStyle = "rgba(226, 232, 240, 0.72)";
                ctx.font = `500 ${10.5 * invZoom}px ui-monospace, SFMono-Regular, Consolas, monospace`;
                ctx.fillText(sizeTxt, textX, ry + 18.5 * invZoom, maxTW);
              }
            }

            ctx.restore();
          }

          // Subtle crisp hairline border
          if (isLarge) {
            roundRectPath(rx + 0.5 * invZoom, ry + 0.5 * invZoom, Math.max(0, rw - invZoom), Math.max(0, rh - invZoom), rad);
            ctx.strokeStyle = sty.wipPct > 0 ? "rgba(251, 191, 36, 0.65)" : "rgba(255, 255, 255, 0.08)";
            ctx.lineWidth = 0.9 * invZoom;
            ctx.stroke();
          }
        }

        if (state.highlightedRva !== null && row[0] === state.highlightedRva) {
          highlightedRect = fr;
        }
      }
    }

    // Crisp hover spotlight ring
    if (state.hoveredFunc) {
      const fr = state.hoveredFunc;
      const pad = 0.8 * invZoom;
      roundRectPath(fr.x + pad, fr.y + pad, Math.max(invZoom, fr.w - pad * 2), Math.max(invZoom, fr.h - pad * 2), 3 * invZoom);
      ctx.strokeStyle = "#ffffff";
      ctx.lineWidth = 1.8 * invZoom;
      ctx.stroke();
    }

    // Highlighted search target
    if (highlightedRect) {
      roundRectPath(highlightedRect.x - invZoom, highlightedRect.y - invZoom, highlightedRect.w + 2 * invZoom, highlightedRect.h + 2 * invZoom, 3.5 * invZoom);
      ctx.strokeStyle = "#fbbf24";
      ctx.lineWidth = 2.4 * invZoom;
      ctx.stroke();
      if (now < state.highlightUntil) {
        requestAnimationFrame(render);
      }
    }

    ctx.restore();
  }

  // ---- Hit Testing ----
  function screenToMap(clientX, clientY) {
    const r = el.canvas.getBoundingClientRect();
    return {
      x: (clientX - r.left - state.panX) / state.zoom,
      y: (clientY - r.top - state.panY) / state.zoom,
    };
  }

  function hitTest(mx, my) {
    for (let gi = 0; gi < state.groupBoxes.length; gi++) {
      const g = state.groupBoxes[gi];
      if (mx >= g.x && mx <= g.x + g.w && my >= g.y && my <= g.y + g.h) {
        if (g.headerH > 0 && my <= g.y + g.headerH) {
          return { type: "header", group: g };
        }
        const funcs = g.funcs;
        for (let fi = 0; fi < funcs.length; fi++) {
          const fr = funcs[fi];
          if (mx >= fr.x && mx <= fr.x + fr.w && my >= fr.y && my <= fr.y + fr.h) {
            return { type: "func", group: g, funcRect: fr };
          }
        }
        return { type: "group", group: g };
      }
    }
    return null;
  }

  const originalOptions = el.filterSelect.innerHTML;
  function updateFilters() {
    state.filter = "all";
    el.filterSelect.innerHTML = originalOptions;
    if (state.mode === "symbols") {
      el.filterSelect.innerHTML = '<option value="all">All symbols</option>';
      el.filterSelect.add(new Option("SDK & PE exports", "sym:sdk_export"));
      el.filterSelect.add(new Option("RTTI vtables", "sym:rtti"));
      el.filterSelect.add(new Option("CRT startup / dtor", "sym:crt"));
      el.filterSelect.add(new Option("IAT import thunks", "sym:iat"));
      el.filterSelect.add(new Option("Unnamed (sub_...)", "sym:auto"));
      return;
    }
    if (!draftMode()) return;
    el.filterSelect.innerHTML = '<option value="all">All in view</option>';
    bands.forEach(([label], i) => {
      if (state.mode === "remaining" && (i < 2 || i > 6)) return;
      if (state.mode === "activity" && (i < 2 || i > 5)) return;
      el.filterSelect.add(new Option(label, "band" + i));
    });
  }

  function renderTopBarProgress() {
    if (!state.data) return;
    const { summary } = state.data;
    const mainPct = state.showNonGame ? summary.matched_code_all_pct : summary.matched_code_pct;
    const fnPct = state.showNonGame ? summary.matched_funcs_all_pct : summary.matched_funcs_pct;
    el.hudCodePct.textContent = `${mainPct.toFixed(2)}%`;
    el.hudCodePct.style.color = "#4ade80";
    el.hudFuncPct.textContent = `${fnPct.toFixed(1)}% funcs`;

    const denom = Math.max(1, state.showNonGame ? summary.all_bytes : summary.game_bytes);
    const segs = state.showNonGame ? [2, 1, 3, 4, 0] : [2, 1, 0];
    el.topProgress.innerHTML = segs.map((code) => {
      const w = (summary.bytes_by_status[code] / denom) * 100;
      return w > 0 ? `<div class="top-progress-seg" style="width:${w}%;background:${STATUS_COLOR[code]}"></div>` : "";
    }).join("");
  }

  function renderCoverage() {
    const { functions, summary } = state.data;
    const panel = document.getElementById("coverage-panel");
    const activity = state.mode === "activity";
    const remaining = state.mode === "remaining";
    const groups = bands.map(() => ({ bytes: 0, count: 0 }));
    let weighted = 0;
    const drafts = [];
    for (const row of functions) {
      const i = band(row);
      groups[i].bytes += row[1];
      groups[i].count++;
      if (i < 2) weighted += row[1];
      if (draft(row)) {
        weighted += row[1] * draft(row).pct / 100;
        drafts.push(row);
      }
    }
    function sum(start, end) {
      return groups.slice(start, end).reduce((a, v) =>
        ({ bytes: a.bytes + v.bytes, count: a.count + v.count }), { bytes: 0, count: 0 });
    }
    const pct = (n) => (100 * n / summary.game_bytes).toFixed(2) + "%";
    const main = activity ? sum(2, 6) : remaining ? sum(2, 7) : sum(0, 4);
    el.sidebarModeTitle.textContent = activity ? "Draft activity" : remaining ? "Remaining work" : "Reconstruction";
    el.updatedLabel.textContent = "Scan " + new Date(state.report.generated_at).toLocaleDateString();
    el.headlineCodePct.textContent = pct(main.bytes);
    el.headlineCodeAllPct.textContent = fmtBytes(main.bytes);
    el.headlineCodeCaption.textContent = activity
      ? "of game code has an unpromoted draft"
      : remaining
        ? "of game code still needs an exact match"
        : "of game code is exact or has a ≥95% draft";
    el.headlineFuncPct.textContent = (100 * main.count / summary.game_funcs).toFixed(2) + "%";
    el.headlineFuncAllPct.textContent = "";
    el.headlineFuncCaption.textContent = fmtInt(main.count) + " of " + fmtInt(summary.game_funcs) + " funcs";

    const line = (label, group, color) => `<div class="coverage-line">
      <span><i style="background:${color}"></i>${label}</span>
      <b>${fmtInt(group.count)}</b><b>${pct(group.bytes)}</b></div>`;
    const header = '<div class="coverage-line"><span>Game code</span><span>Funcs</span><span>Bytes</span></div>';

    panel.innerHTML = header + [["Exact", 2], ["≥99%", 3], ["≥95%", 4], ["Attempted", 6]]
      .map(([name, end]) => line(name, sum(0, end), bands[end - 1][1])).join("") +
      `<p>Weighted similarity <strong>${pct(weighted)}</strong></p>
      <small>Each threshold includes exact matches. Similarity estimates byte closeness only.</small>`;

    if (activity || remaining) {
      panel.innerHTML = activity
        ? "<strong>Recently edited drafts</strong><p>Best variant per address by file modification time.</p>"
        : "<strong>Closest drafts</strong><p>Ranked by similarity, then target size.</p>";
      const ordered = drafts.filter(matchesFilter).sort((a, b) => activity
        ? draft(b).updated - draft(a).updated
        : draft(b).pct - draft(a).pct || b[1] - a[1]);
      if (!ordered.length) panel.append("No compiled drafts in this filter.");
      for (const row of ordered.slice(0, 8)) {
        const btn = document.createElement("button");
        btn.className = "draft-link";
        btn.title = funcName(row) + " · " + new Date(draft(row).updated * 1000).toLocaleString();
        const detail = activity ? new Date(draft(row).updated * 1000).toLocaleDateString() : fmtBytes(row[1]);
        btn.textContent = vaHex(row[0]) + " · " + draft(row).pct.toFixed(2) + "% · " + detail;
        btn.onclick = () => openInspector(row);
        panel.appendChild(btn);
      }
      if (ordered.length) {
        const download = document.createElement("button");
        download.className = "text-btn";
        download.textContent = "Download " + fmtInt(ordered.length) + " drafts as CSV";
        download.onclick = () => {
          const lines = ["va,similarity_pct,target_bytes,compiled_bytes,differences,variants,modified_utc"];
          for (const row of ordered) {
            const d = draft(row);
            lines.push([vaHex(row[0]), d.pct, row[1], d.compiled, d.diff, d.variants,
              new Date(d.updated * 1000).toISOString()].join(","));
          }
          const link = document.createElement("a");
          link.href = URL.createObjectURL(new Blob([lines.join("\r\n")], { type: "text/csv" }));
          link.download = "drafts-" + state.filter + ".csv";
          link.click();
          setTimeout(() => URL.revokeObjectURL(link.href), 1000);
        };
        panel.appendChild(download);
      }
    }

    el.stackedBar.innerHTML = "";
    el.legendList.innerHTML = header;
    const barBytes = remaining || activity ? main.bytes : summary.game_bytes;
    bands.forEach(([label, color], i) => {
      if (i === 7 || (i < 2 && (remaining || activity)) || (i === 6 && activity)) return;
      const width = 100 * groups[i].bytes / Math.max(1, barBytes);
      el.stackedBar.insertAdjacentHTML("beforeend", `<div style="width:${width}%;background:${color}"></div>`);
      const button = document.createElement("button");
      button.className = "band-filter";
      button.innerHTML = line(label, groups[i], color);
      button.setAttribute("aria-pressed", String(state.filter === "band" + i));
      button.onclick = () => {
        el.filterSelect.value = state.filter === "band" + i ? "all" : "band" + i;
        el.filterSelect.dispatchEvent(new Event("change"));
      };
      el.legendList.appendChild(button);
    });
  }

  // ---- Sidebar Rendering ----
  function renderSidebar() {
    if (!state.data) return;
    const { meta, summary, functions } = state.data;

    renderTopBarProgress();
    el.updatedLabel.textContent = meta.updated_display || meta.updated_at;
    el.metaBinary.textContent = `${meta.binary_name} (${fmtBytes(summary.all_bytes)})`;
    el.metaExpectedCc.textContent = meta.expected_compiler;
    el.metaActiveCc.textContent = meta.active_compiler;

    document.getElementById("sidebar-explainer").hidden = draftMode();
    document.getElementById("coverage-panel").hidden = !draftMode();
    if (draftMode()) return renderCoverage();

    if (state.mode === "matched") {
      el.sidebarModeTitle.textContent = "Matched C++";
      const mainPct = summary.matched_code_pct;
      el.headlineCodePct.textContent = `${mainPct.toFixed(2)}%`;
      el.headlineCodeAllPct.textContent = `(${summary.matched_code_all_pct.toFixed(2)}%)`;
      el.headlineCodeCaption.textContent = "of game code matches byte for byte";

      const fnPct = summary.matched_funcs_pct;
      el.headlineFuncPct.textContent = `${fnPct.toFixed(2)}%`;
      el.headlineFuncAllPct.textContent = `(${summary.matched_funcs_all_pct.toFixed(2)}%)`;
      el.headlineFuncCaption.textContent = `of funcs · ${fmtInt(summary.matched_funcs)} / ${fmtInt(summary.game_funcs)}`;

      const barOrder = state.showNonGame ? [2, 1, 3, 4, 0] : [2, 1, 0];
      const barDenom = Math.max(1, state.showNonGame ? summary.all_bytes : summary.game_bytes);
      el.stackedBar.innerHTML = "";
      for (const code of barOrder) {
        const w = (summary.bytes_by_status[code] / barDenom) * 100;
        if (w <= 0) continue;
        const seg = document.createElement("div");
        seg.className = "progress-seg";
        seg.style.width = `${w}%`;
        seg.style.background = STATUS_COLOR[code];
        el.stackedBar.appendChild(seg);
      }

      el.legendList.innerHTML = "";
      // Show Near-Match WIP count row when glowWip is on & drafts.json is loaded
      if (state.glowWip && state.report) {
        let wipCnt = 0, wipBytes = 0;
        for (let i = 0; i < functions.length; i++) {
          if (isNearWip(functions[i])) {
            wipCnt++;
            wipBytes += functions[i][1];
          }
        }
        if (wipCnt > 0) {
          const wPct = (wipBytes / Math.max(1, summary.game_bytes)) * 100;
          const row = document.createElement("div");
          row.className = "legend-row";
          row.title = "Switch to Reconstruction to filter near-match drafts";
          row.addEventListener("click", () => document.querySelector('[data-mode="remaining"]').click());
          row.innerHTML = `
            <div class="legend-left">
              <span class="legend-swatch" style="background:${WIP_COLOR}"></span>
              <div>
                <div class="legend-name">Near-match WIP</div>
                <div class="legend-sub">≥95% similarity</div>
              </div>
            </div>
            <div class="legend-right">
              <div class="legend-pct">${wPct.toFixed(2)}% <span>of code</span></div>
              <div class="legend-count">${fmtInt(wipCnt)} funcs</div>
            </div>
          `;
          el.legendList.appendChild(row);
        }
      }

      for (const item of STATUS_META) {
        const c = item.code;
        const count = summary.count_by_status[c];
        const codePct = summary.pct_game_bytes_by_status[c];
        const funcPct = summary.pct_game_funcs_by_status[c];

        const row = document.createElement("div");
        row.className = "legend-row";
        row.title = `Click to filter: ${item.label}`;
        row.addEventListener("click", () => {
          if ((item.key === "library" || item.key === "sdk") && !state.showNonGame) {
            state.showNonGame = true;
            el.chkNonGame.checked = true;
          }
          el.filterSelect.value = state.filter === item.key ? "all" : item.key;
          state.filter = el.filterSelect.value;
          computeLayout();
        });

        row.innerHTML = `
          <div class="legend-left">
            <span class="legend-swatch" style="background:${item.color}"></span>
            <div>
              <div class="legend-name">${item.label}</div>
              ${item.sub ? `<div class="legend-sub">${item.sub}</div>` : ""}
            </div>
          </div>
          <div class="legend-right">
            ${
              item.counted
                ? `<div class="legend-pct">${codePct.toFixed(2)}% <span>of code</span></div>
                   <div class="legend-funcs">${funcPct.toFixed(2)}% <span>funcs</span></div>`
                : `<div class="legend-not-counted">not counted</div>`
            }
            <div class="legend-count">${fmtInt(count)} funcs</div>
          </div>
        `;
        el.legendList.appendChild(row);
      }
    } else {
      el.sidebarModeTitle.textContent = "Symbols map";
      const counts = { sdk_export: 0, rtti: 0, crt: 0, iat: 0, auto: 0 };
      const bytes = { sdk_export: 0, rtti: 0, crt: 0, iat: 0, auto: 0 };
      for (let i = 0; i < functions.length; i++) {
        const k = classifySymbolKind(functions[i]);
        counts[k]++;
        bytes[k] += functions[i][1];
      }
      const namedCount = functions.length - counts.auto;
      const namedBytes = summary.all_bytes - bytes.auto;
      const namedBytePct = (namedBytes / Math.max(1, summary.all_bytes)) * 100;
      const namedFnPct = (namedCount / Math.max(1, functions.length)) * 100;

      el.headlineCodePct.textContent = `${namedBytePct.toFixed(1)}%`;
      el.headlineCodeAllPct.textContent = `(${fmtBytes(namedBytes)})`;
      el.headlineCodeCaption.textContent = "of binary code has a resolved symbol";
      el.headlineFuncPct.textContent = `${namedFnPct.toFixed(1)}%`;
      el.headlineFuncAllPct.textContent = "";
      el.headlineFuncCaption.textContent = `${fmtInt(namedCount)} / ${fmtInt(functions.length)} funcs`;

      // Sync top HUD to Symbols %
      el.hudCodePct.textContent = `${namedBytePct.toFixed(1)}%`;
      el.hudCodePct.style.color = "#22d3ee";
      el.hudFuncPct.textContent = `${namedFnPct.toFixed(1)}% named`;

      const symItems = [
        { key: "sdk_export", label: "SDK & PE exports", sub: "skyhook-sdk + exports", color: SYM_COLOR.sdk_export },
        { key: "rtti",       label: "RTTI vtables",     sub: "class virtual methods", color: SYM_COLOR.rtti },
        { key: "crt",        label: "CRT startup / dtor", sub: ".CRT$XCU & atexit",   color: SYM_COLOR.crt },
        { key: "iat",        label: "IAT import thunks",sub: "DLL jump stubs",        color: SYM_COLOR.iat },
        { key: "auto",       label: "Unnamed (sub_...)",sub: "needs identification",  color: SYM_COLOR.auto },
      ];

      el.stackedBar.innerHTML = "";
      el.topProgress.innerHTML = "";
      for (const s of symItems) {
        const w = (bytes[s.key] / Math.max(1, summary.all_bytes)) * 100;
        if (w <= 0) continue;
        const seg = document.createElement("div");
        seg.className = "progress-seg";
        seg.style.width = `${w}%`;
        seg.style.background = s.color;
        el.stackedBar.appendChild(seg);
        el.topProgress.insertAdjacentHTML("beforeend", `<div class="top-progress-seg" style="width:${w}%;background:${s.color}"></div>`);
      }

      el.legendList.innerHTML = "";
      for (const s of symItems) {
        const bp = ((bytes[s.key] / Math.max(1, summary.all_bytes)) * 100).toFixed(2);
        const filterKey = "sym:" + s.key;
        const row = document.createElement("div");
        row.className = "legend-row";
        row.title = `Click to filter: ${s.label}`;
        row.addEventListener("click", () => {
          if ((s.key === "crt" || s.key === "iat") && !state.showNonGame) {
            state.showNonGame = true;
            el.chkNonGame.checked = true;
          }
          el.filterSelect.value = state.filter === filterKey ? "all" : filterKey;
          state.filter = el.filterSelect.value;
          computeLayout();
        });
        row.innerHTML = `
          <div class="legend-left">
            <span class="legend-swatch" style="background:${s.color}"></span>
            <div>
              <div class="legend-name">${s.label}</div>
              <div class="legend-sub">${s.sub}</div>
            </div>
          </div>
          <div class="legend-right">
            <div class="legend-pct">${bp}% <span>of code</span></div>
            <div class="legend-count">${fmtInt(counts[s.key])} funcs</div>
          </div>
        `;
        el.legendList.appendChild(row);
      }
    }
  }

  // ---- Focus Group ----
  function setFocusGroup(groupObj) {
    state.focusGroupKey = groupObj ? groupObj.key : null;
    resetView();
    if (!groupObj) {
      el.focusBanner.classList.add("hidden");
      el.backBtn.disabled = true;
    } else {
      el.focusBannerTitle.textContent = `${groupObj.label}${groupObj.description ? " — " + groupObj.description : ""}`;
      el.focusBannerStats.textContent = `${fmtInt(groupObj.funcs.length)} funcs · ${fmtBytes(groupObj.bytes)} · ${groupObj.pct.toFixed(1)}% matched`;
      el.focusBanner.classList.remove("hidden");
      el.backBtn.disabled = false;
    }
    computeLayout();
  }

  function resetView() {
    state.zoom = 1.0;
    state.panX = 0;
    state.panY = 0;
    el.zoomSlider.value = "100";
    render();
  }

  function clampPan() {
    if (state.zoom <= 1.001) {
      state.panX = 0;
      state.panY = 0;
      return;
    }
    state.panX = Math.min(0, Math.max(state.mapWidth * (1 - state.zoom), state.panX));
    state.panY = Math.min(0, Math.max(state.mapHeight * (1 - state.zoom), state.panY));
  }

  // ---- Function Inspector Drawer ----
  async function openInspector(row) {
    state.selectedFunc = row;
    const rva = row[0];
    const sz = row[1];
    const subIdx = row[2];
    const st = row[3];
    const name = funcName(row);
    const va = vaHex(rva);
    const sub = state.data.subsystems[subIdx];

    el.inspector.classList.remove("hidden");
    el.inspName.textContent = name;
    el.inspAddr.textContent = `${va}  (RVA 0x${rva.toString(16)})  ·  ${fmtInt(sz)} bytes`;

    el.inspPills.innerHTML = `
      <span class="badge" style="border-color:${STATUS_COLOR[st]};color:#fff">${STATUS_NAME[st]}</span>
      <span class="badge">${escapeHtml(subName(sub))}</span>
      ${
        row[5]
          ? `<a class="badge" href="${REPO_URL}/blob/main/${encodeURI(row[5])}" target="_blank" rel="noopener" style="color:#60a5fa;text-decoration:none">${escapeHtml(row[5])} ↗</a>`
          : ""
      }
    `;

    const d = draft(row);
    const details = document.getElementById("draft-details");
    details.hidden = !d;
    if (d) {
      details.textContent = [
        `Unpromoted draft · ${d.pct.toFixed(2)}% similarity · ${d.diff} differences`,
        `Target ${sz} B · Compiled ${d.compiled} B · ${d.variants} compiled variant(s)`,
        d.hints && d.hints.length ? "Possible causes · " + d.hints.join(", ") : "",
        d.offsets && d.offsets.length ? "First differing offsets " + d.offsets.map((n) => "+0x" + n.toString(16)).join(", ") : "",
        "Best draft modified " + new Date(d.updated * 1000).toLocaleString(),
      ].filter(Boolean).join("\n");
    }

    const safeSym = name.replace(/[^A-Za-z0-9_]/g, "_");
    el.inspStub.textContent =
      `// @decomp va=${va} symbol=${safeSym} status=matched name=${name} subsys=${sub.id}\n` +
      `extern "C" DECOMP_NOINLINE void ${safeSym}()\n{\n    // TODO: implement (${sz} bytes)\n}`;

    el.ovName.value = name;
    el.ovSubsys.innerHTML = state.data.subsystems
      .map((s) => `<option value="${s.id}" ${s.id === sub.id ? "selected" : ""}>${escapeHtml(subName(s))}</option>`)
      .join("");
    const codeToStatus = { 0: "unmatched", 1: "matched", 2: "cleaned", 3: "library", 4: "sdk" };
    el.ovStatus.value = codeToStatus[st] || "unmatched";
    el.ovMsg.textContent = "";

    el.inspStrings.innerHTML = "";
    el.inspStringsWrap.classList.add("hidden");
    el.inspDisasm.textContent = "Disassembling from r5apex.exe…";
    el.inspDisasmCount.textContent = "";

    if (!IS_LOCAL_SERVER) {
      el.inspDisasm.textContent =
        "Viewing static GitHub Pages snapshot.\n\n" +
        "To inspect live x86-64 disassembly from game/r5apex.exe or save overrides:\n" +
        "  python tools/serve_dashboard.py\n" +
        "  # or CLI:\n" +
        `  python tools/diff_func.py ${va}`;
      return;
    }

    try {
      const scan = draft(row) ? "&scan=" + encodeURIComponent(state.report.generated_at) : "";
      const resp = await fetch(`/api/disasm?rva=0x${rva.toString(16)}&limit=400${scan}`);
      if (!resp.ok) throw new Error(`HTTP ${resp.status}`);
      const dis = await resp.json();
      if (state.selectedFunc !== row) return;
      if (dis.strings && dis.strings.length) {
        el.inspStringsWrap.classList.remove("hidden");
        el.inspStrings.innerHTML = dis.strings
          .slice(0, 12)
          .map((s) => `<div class="str-chip">${escapeHtml(s)}</div>`)
          .join("");
      }
      el.inspDisasmCount.textContent = `${dis.instructions.length}${dis.truncated_insns ? "+" : ""} insns`;
      el.inspDisasm.textContent = (dis.draft_diff ? dis.draft_diff + "\n\nTarget instructions\n" : "") + dis.instructions
        .map((ins) => {
          const cmt = ins.comment ? `  ; ${ins.comment}` : "";
          return `${ins.off.padStart(6)}  ${ins.mnemonic.padEnd(8)} ${ins.op_str}${cmt}`;
        })
        .join("\n");
    } catch {
      el.inspDisasm.textContent =
        "Live disassembly unavailable (run via `python tools/serve_dashboard.py` to enable /api/disasm).";
    }
  }

  function escapeHtml(s) {
    return String(s).replace(/[&<>"']/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c]));
  }

  // ---- Search ----
  function runSearch(q) {
    const query = q.trim().toLowerCase();
    if (!query || !state.data) {
      el.searchResults.classList.add("hidden");
      return;
    }

    const strippedHex = query.replace(/^0x/, "");
    const isHex = /^[0-9a-f]{4,16}$/.test(strippedHex);
    const funcs = state.data.functions;
    const subs = state.data.subsystems;
    const hits = [];

    for (let i = 0; i < funcs.length; i++) {
      const row = funcs[i];
      if (draftMode() && !matchesFilter(row)) continue;
      const name = funcName(row);
      const va = vaHex(row[0]);
      const rvaS = row[0].toString(16);
      if (
        name.toLowerCase().includes(query) ||
        (row[5] && row[5].toLowerCase().includes(query)) ||
        (isHex && (va.includes(strippedHex) || rvaS.includes(strippedHex)))
      ) {
        hits.push(row);
        if (hits.length >= 25) break;
      }
    }

    if (!hits.length) {
      el.searchResults.innerHTML = `<div class="search-item"><div class="search-item-sub">No matching functions</div></div>`;
      el.searchResults.classList.remove("hidden");
      return;
    }

    el.searchResults.innerHTML = hits
      .map((row, idx) => `
        <div class="search-item" data-idx="${idx}">
          <div class="search-item-main">
            <div class="search-item-name">${escapeHtml(funcName(row))}</div>
            <div class="search-item-sub">${vaHex(row[0])} · ${fmtBytes(row[1])} · ${escapeHtml(subName(subs[row[2]]))}</div>
          </div>
          <span class="search-dot" style="background:${tileColor(row)}"></span>
        </div>`)
      .join("");
    el.searchResults.classList.remove("hidden");

    el.searchResults.querySelectorAll(".search-item").forEach((node) => {
      node.addEventListener("click", () => {
        const row = hits[Number(node.dataset.idx)];
        el.searchResults.classList.add("hidden");
        if ((row[3] === 3 || row[3] === 4) && !state.showNonGame) {
          state.showNonGame = true;
          el.chkNonGame.checked = true;
          renderSidebar();
          computeLayout();
        }
        state.highlightedRva = row[0];
        state.highlightUntil = performance.now() + 5000;
        if (state.focusGroupKey !== null) {
          setFocusGroup(null);
        } else {
          render();
        }
        openInspector(row);
      });
    });
  }

  // ---- Events ----
  el.canvas.addEventListener("mousemove", (e) => {
    if (state.isDragging) {
      const dx = e.clientX - state.dragStartX;
      const dy = e.clientY - state.dragStartY;
      if (Math.abs(dx) > 3 || Math.abs(dy) > 3) state.movedDuringDrag = true;
      state.panX = state.dragOriginPanX + dx;
      state.panY = state.dragOriginPanY + dy;
      clampPan();
      render();
      return;
    }

    const pt = screenToMap(e.clientX, e.clientY);
    const hit = hitTest(pt.x, pt.y);

    if (!hit) {
      if (state.hoveredFunc || state.hoveredGroup) {
        state.hoveredFunc = null;
        state.hoveredGroup = null;
        el.tooltip.classList.add("hidden");
        el.canvas.style.cursor = "default";
        render();
      }
      return;
    }

    if (hit.type === "header") {
      state.hoveredFunc = null;
      const changed = state.hoveredGroup !== hit.group;
      state.hoveredGroup = hit.group;
      el.canvas.style.cursor = "pointer";
      const g = hit.group;
      el.tooltip.innerHTML = `
        <div class="tt-name">${escapeHtml(g.label)}</div>
        ${g.description ? `<div class="tt-src" style="color:var(--text-dim)">${escapeHtml(g.description)}</div>` : ""}
        <div class="tt-grid">
          <div class="tt-row"><span>Functions</span><span>${fmtInt(g.funcs.length)}</span></div>
          <div class="tt-row"><span>Total size</span><span>${fmtBytes(g.bytes)}</span></div>
          <div class="tt-row"><span>Matched</span><span>${g.pct.toFixed(2)}%</span></div>
          <div class="tt-row"><span>Action</span><span>Click to ${state.focusGroupKey === g.key ? "zoom out" : "zoom in ↗"}</span></div>
        </div>
      `;
      positionTooltip(e.clientX, e.clientY);
      if (changed) render();
      return;
    }

    if (hit.type === "func") {
      state.hoveredGroup = null;
      const changed = state.hoveredFunc !== hit.funcRect;
      state.hoveredFunc = hit.funcRect;
      el.canvas.style.cursor = "pointer";
      const row = hit.funcRect.item;
      const sub = state.data.subsystems[row[2]];
      const d = draft(row);
      const stText = d ? `${d.pct.toFixed(2)}% draft (${d.diff} diff)` : STATUS_NAME[row[3]];
      el.tooltip.innerHTML = `
        <div class="tt-name">${escapeHtml(funcName(row))}</div>
        ${row[5] ? `<div class="tt-src">${escapeHtml(row[5])}</div>` : ""}
        <div class="tt-grid">
          <div class="tt-row"><span>Address</span><span>${vaHex(row[0])}</span></div>
          <div class="tt-row"><span>Size</span><span>${fmtInt(row[1])} B (${fmtBytes(row[1])})</span></div>
          <div class="tt-row"><span>Subsystem</span><span>${escapeHtml(subName(sub))}</span></div>
          <div class="tt-row"><span>Status</span><span>${escapeHtml(stText)}</span></div>
        </div>
      `;
      positionTooltip(e.clientX, e.clientY);
      if (changed) render();
      return;
    }
  });

  function positionTooltip(cx, cy) {
    el.tooltip.classList.remove("hidden");
    const tw = el.tooltip.offsetWidth;
    const th = el.tooltip.offsetHeight;
    let left = cx + 14;
    let top = cy + 14;
    if (left + tw > window.innerWidth - 10) left = cx - tw - 14;
    if (top + th > window.innerHeight - 10) top = cy - th - 14;
    el.tooltip.style.left = `${left}px`;
    el.tooltip.style.top = `${top}px`;
  }

  el.canvas.addEventListener("mouseleave", () => {
    state.hoveredFunc = null;
    state.hoveredGroup = null;
    el.tooltip.classList.add("hidden");
    render();
  });

  el.canvas.addEventListener("mousedown", (e) => {
    if (e.button !== 0) return;
    state.isDragging = true;
    state.movedDuringDrag = false;
    state.dragStartX = e.clientX;
    state.dragStartY = e.clientY;
    state.dragOriginPanX = state.panX;
    state.dragOriginPanY = state.panY;
  });

  window.addEventListener("mouseup", () => {
    state.isDragging = false;
  });

  el.canvas.addEventListener("click", (e) => {
    if (state.movedDuringDrag) return;
    const pt = screenToMap(e.clientX, e.clientY);
    const hit = hitTest(pt.x, pt.y);
    if (!hit) return;
    if (hit.type === "header") {
      setFocusGroup(state.focusGroupKey === hit.group.key ? null : hit.group);
    } else if (hit.type === "func") {
      openInspector(hit.funcRect.item);
    }
  });

  el.canvas.addEventListener(
    "wheel",
    (e) => {
      e.preventDefault();
      const r = el.canvas.getBoundingClientRect();
      const mx = e.clientX - r.left;
      const my = e.clientY - r.top;
      const oldZoom = state.zoom;
      const factor = e.deltaY < 0 ? 1.18 : 1 / 1.18;
      const newZoom = Math.min(6, Math.max(1, oldZoom * factor));
      state.panX = mx - ((mx - state.panX) / oldZoom) * newZoom;
      state.panY = my - ((my - state.panY) / oldZoom) * newZoom;
      state.zoom = newZoom;
      clampPan();
      el.zoomSlider.value = String(Math.round(state.zoom * 100));
      render();
    },
    { passive: false }
  );

  // Sidebar collapse toggle
  el.sidebarToggle.addEventListener("click", () => {
    const collapsed = el.sidebar.classList.toggle("collapsed");
    el.sidebarToggle.classList.toggle("active", !collapsed);
    el.sidebarToggle.setAttribute("aria-pressed", String(!collapsed));
    setTimeout(computeLayout, 180);
  });

  // Mode toggle
  document.querySelectorAll(".mode-btn").forEach((btn) => {
    btn.addEventListener("click", () => {
      document.querySelectorAll(".mode-btn").forEach((b) => {
        b.classList.remove("active");
        b.setAttribute("aria-selected", "false");
      });
      btn.classList.add("active");
      btn.setAttribute("aria-selected", "true");
      state.mode = btn.dataset.mode;
      updateFilters();
      renderSidebar();
      setFocusGroup(null);
    });
  });

  // Layout grouping toggle
  document.querySelectorAll(".layout-btn").forEach((btn) => {
    btn.addEventListener("click", () => {
      document.querySelectorAll(".layout-btn").forEach((b) => b.classList.remove("active"));
      btn.classList.add("active");
      state.layout = btn.dataset.layout;
      setFocusGroup(null);
    });
  });

  el.chkFocus.addEventListener("change", () => {
    state.focusRemaining = el.chkFocus.checked;
    render();
  });

  el.chkWip.addEventListener("change", () => {
    state.glowWip = el.chkWip.checked;
    renderSidebar();
    render();
  });

  el.chkNonGame.addEventListener("change", () => {
    state.showNonGame = el.chkNonGame.checked;
    renderSidebar();
    computeLayout();
  });

  el.filterSelect.addEventListener("change", () => {
    state.filter = el.filterSelect.value;
    if (draftMode()) renderSidebar();
    computeLayout();
  });

  el.zoomSlider.addEventListener("input", () => {
    const oldZoom = state.zoom;
    const newZoom = Number(el.zoomSlider.value) / 100;
    const cx = state.mapWidth * 0.5;
    const cy = state.mapHeight * 0.5;
    state.panX = cx - ((cx - state.panX) / oldZoom) * newZoom;
    state.panY = cy - ((cy - state.panY) / oldZoom) * newZoom;
    state.zoom = newZoom;
    clampPan();
    render();
  });

  el.fitBtn.addEventListener("click", resetView);
  el.backBtn.addEventListener("click", () => setFocusGroup(null));
  el.focusBackBtn.addEventListener("click", () => setFocusGroup(null));
  el.refreshBtn.addEventListener("click", () => loadData(true));

  el.verifyBtn.addEventListener("click", async () => {
    el.verifyBtn.disabled = true;
    el.verifyBtn.textContent = "Verifying…";
    try {
      const resp = await fetch("/api/verify", { method: "POST" });
      const res = await resp.json();
      await loadData(false);
      showToast(res.ok ? "Verify complete — map updated!" : "Verify finished with warnings (check console)");
    } catch {
      showToast("Start via `python tools/serve_dashboard.py` to run Verify from browser.");
    } finally {
      el.verifyBtn.disabled = false;
      el.verifyBtn.textContent = "Verify";
    }
  });

  el.searchInput.addEventListener("input", (e) => runSearch(e.target.value));
  document.addEventListener("click", (e) => {
    if (!e.target.closest(".search-wrap")) el.searchResults.classList.add("hidden");
  });

  el.inspClose.addEventListener("click", () => el.inspector.classList.add("hidden"));
  el.copyStubBtn.addEventListener("click", () => {
    navigator.clipboard.writeText(el.inspStub.textContent);
    showToast("Copied @decomp stub to clipboard");
  });

  el.ovForm.addEventListener("submit", async (e) => {
    e.preventDefault();
    if (!state.selectedFunc) return;
    const va = vaHex(state.selectedFunc[0]);
    try {
      const resp = await fetch("/api/override", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({
          va,
          name: el.ovName.value.trim(),
          subsystem: el.ovSubsys.value,
          status: el.ovStatus.value,
        }),
      });
      if (!resp.ok) throw new Error();
      el.ovMsg.textContent = "Saved!";
      await loadData(false);
    } catch {
      el.ovMsg.textContent = "Server required to save";
    }
  });

  el.helpBtn.addEventListener("click", () => el.helpModal.classList.remove("hidden"));
  el.helpClose.addEventListener("click", () => el.helpModal.classList.add("hidden"));
  el.helpModal.addEventListener("click", (e) => {
    if (e.target === el.helpModal) el.helpModal.classList.add("hidden");
  });

  window.addEventListener("keydown", (e) => {
    if (e.key === "Escape") {
      if (!el.helpModal.classList.contains("hidden")) {
        el.helpModal.classList.add("hidden");
      } else if (!el.inspector.classList.contains("hidden")) {
        el.inspector.classList.add("hidden");
      } else if (state.focusGroupKey !== null) {
        setFocusGroup(null);
      }
    }
  });

  let resizeTimer;
  window.addEventListener("resize", () => {
    clearTimeout(resizeTimer);
    resizeTimer = setTimeout(computeLayout, 80);
  });

  // ---- Data Loading ----
  async function loadData(notify = false) {
    try {
      const resp = await fetch(`data/progress.json?t=${Date.now()}`);
      if (!resp.ok) throw new Error(`HTTP ${resp.status}`);
      const json = await resp.json();
      state.report = await fetch(`data/drafts.json?t=${Date.now()}`)
        .then((r) => (r.ok ? r.json() : null))
        .catch(() => null);
      state.data = json;
      for (const btn of document.querySelectorAll(".mode-btn")) {
        btn.disabled = !state.report && !["matched", "symbols"].includes(btn.dataset.mode);
      }
      if (!state.report && draftMode()) document.querySelector('[data-mode="matched"]').click();
      state.imgBase = BigInt(json.meta.image_base);
      el.loading.classList.add("hidden");
      renderSidebar();
      computeLayout();
      if (notify) showToast("Reloaded progress.json");
    } catch (err) {
      el.loading.textContent = `Failed to load data/progress.json (${err.message}). Run tools/export_dashboard_data.py first.`;
    }
  }

  if (!IS_LOCAL_SERVER) {
    el.verifyBtn.classList.add("hidden");
    const ovSec = el.ovForm.closest(".insp-section");
    if (ovSec) ovSec.classList.add("hidden");
  }

  loadData(false);
})();
