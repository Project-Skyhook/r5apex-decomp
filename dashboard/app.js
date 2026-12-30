/* r5apex.exe Decomp — Interactive 60fps Canvas2D Squarified Treemap Dashboard */

(() => {
  "use strict";

  const STATUS_META = [
    { code: 2, key: "cleaned",   label: "Cleaned up",        sub: "readable code",         color: "#49c964", counted: true },
    { code: 1, key: "matched",   label: "Still to clean up", sub: "matched, but raw code", color: "#4fa3ff", counted: true },
    { code: 3, key: "library",   label: "Library and filler",sub: "nothing to clean up",   color: "#9b5de5", counted: false },
    { code: 4, key: "sdk",       label: "SDK or linker",     sub: "no C++ to write",       color: "#e69524", counted: false },
    { code: 0, key: "unmatched", label: "Not matched yet",   sub: "",                      color: "#3b4758", counted: true },
  ];

  const STATUS_COLOR = {
    0: "#3b4758",
    1: "#4fa3ff",
    2: "#49c964",
    3: "#9b5de5",
    4: "#e69524",
  };

  const STATUS_NAME = {
    0: "Not matched yet",
    1: "Still to clean up (matched)",
    2: "Cleaned up",
    3: "Library and filler",
    4: "SDK or linker",
  };

  const SYM_COLOR = {
    sdk_export: "#22d3ee", // skyhook-sdk or PE export
    rtti:       "#60a5fa", // RTTI vtable method
    crt:        "#9b5de5", // dynamic initializer / atexit
    iat:        "#e69524", // IAT import thunk
    auto:       "#2d3748", // unnamed sub_...
  };

  const REPO_URL = "https://github.com/Project-Skyhook/r5apex-decomp";
  const IS_LOCAL_SERVER =
    location.hostname === "127.0.0.1" ||
    location.hostname === "localhost" ||
    location.hostname === "[::1]";

  const state = {
    data: null,
    imgBase: 0x140000000n,
    mode: "matched",
    filter: "all",
    focusSubsys: null,     // null or subsystem index
    zoom: 1.0,
    panX: 0,
    panY: 0,
    isDragging: false,
    dragStartX: 0,
    dragStartY: 0,
    dragOriginPanX: 0,
    dragOriginPanY: 0,
    movedDuringDrag: false,

    // Layout cache (in logical map coordinates before zoom/pan)
    mapWidth: 0,
    mapHeight: 0,
    groupBoxes: [],        // [{ subIdx, x, y, w, h, headerH, funcs: [...] }]
    hoveredFunc: null,
    hoveredGroup: null,
    selectedFunc: null,
    highlightedRva: null,
    highlightUntil: 0,
  };

  // DOM refs
  const el = {
    canvas: document.getElementById("treemap-canvas"),
    viewport: document.getElementById("canvas-viewport"),
    loading: document.getElementById("loading-overlay"),
    tooltip: document.getElementById("tooltip"),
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

  function funcName(row) {
    if (row[4]) return row[4];
    return "sub_" + (state.imgBase + BigInt(row[0])).toString(16);
  }

  function classifySymbolKind(row) {
    const nm = row[4];
    if (!nm) return "auto";
    if (nm.startsWith("__imp_")) return "iat";
    if (nm.startsWith("dynamic_initializer_") || nm.startsWith("dynamic_atexit_")) return "crt";
    if (nm.includes("::vfunc_") || nm.startsWith("shared_vfunc_")) return "rtti";
    return "sdk_export";
  }

  function tileColor(row) {
    if (state.mode === "symbols") {
      return SYM_COLOR[classifySymbolKind(row)];
    }
    if (draftMode()) return bands[band(row)][1];
    const st = row[3];
    if (st === 0) {
      // Subtle shade variation for unmatched tiles so dense regions stay visually crisp
      const sz = row[1];
      if (sz >= 4096) return "#45546a";
      if (sz >= 1024) return "#3d4b5f";
      if (sz >= 256)  return "#374355";
      return "#313c4c";
    }
    return STATUS_COLOR[st] || "#3b4758";
  }

  function matchesFilter(row) {
    const f = state.filter;
    if (state.mode === "remaining" && row[3] !== 0) return false;
    if (state.mode === "activity" && !draft(row)) return false;
    if (f.startsWith("band")) return band(row) === Number(f.slice(4));
    if (f === "all") return true;
    const st = row[3];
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

  // ---- Squarified Treemap (Bruls, Huizing, van Wijk) ----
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
      const horiz = rw >= rh; // lay out vertical strip along left edge when wider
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

    // Group filtered functions by subsystem
    const buckets = Array.from({ length: subs.length }, () => []);
    for (let i = 0; i < allFuncs.length; i++) {
      const row = allFuncs[i];
      if (state.focusSubsys !== null && row[2] !== state.focusSubsys) continue;
      if (!matchesFilter(row)) continue;
      buckets[row[2]].push(row);
    }

    const activeGroups = [];
    for (let sIdx = 0; sIdx < subs.length; sIdx++) {
      const list = buckets[sIdx];
      if (!list.length) continue;
      list.sort((a, b) => b[1] - a[1]); // largest functions first for clean squarification
      let bytes = 0;
      for (let i = 0; i < list.length; i++) bytes += list[i][1];
      activeGroups.push({ subIdx: sIdx, sub: subs[sIdx], list, bytes });
    }
    activeGroups.sort((a, b) => b.bytes - a.bytes);

    const pad = 6;
    const outer = squarify(
      activeGroups,
      pad,
      pad,
      W - pad * 2,
      H - pad * 2,
      (g) => g.bytes
    );

    const groupGap = 5;
    const headerH = 22;
    const built = [];

    for (const gRect of outer) {
      const gx = gRect.x + groupGap * 0.5;
      const gy = gRect.y + groupGap * 0.5;
      const gw = Math.max(1, gRect.w - groupGap);
      const gh = Math.max(1, gRect.h - groupGap);
      const bodyY = gy + headerH;
      const bodyH = Math.max(1, gh - headerH - 2);
      const bodyX = gx + 1;
      const bodyW = Math.max(1, gw - 2);

      const fnRects = squarify(gRect.item.list, bodyX, bodyY, bodyW, bodyH, (r) => r[1]);
      built.push({
        subIdx: gRect.item.subIdx,
        sub: gRect.item.sub,
        x: gx,
        y: gy,
        w: gw,
        h: gh,
        headerH,
        bodyX,
        bodyY,
        bodyW,
        bodyH,
        funcs: fnRects,
      });
    }

    state.groupBoxes = built;
    render();
  }

  // ---- Canvas Render ----
  function render() {
    const W = state.mapWidth;
    const H = state.mapHeight;
    if (!W || !H) return;

    ctx.save();
    ctx.fillStyle = "#090d12";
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

    for (let gi = 0; gi < state.groupBoxes.length; gi++) {
      const g = state.groupBoxes[gi];
      if (g.x + g.w < viewX0 || g.x > viewX1 || g.y + g.h < viewY0 || g.y > viewY1) continue;

      // Group background & border
      ctx.fillStyle = "#121821";
      ctx.fillRect(g.x, g.y, g.w, g.h);

      // Header bar
      const isHoverHeader = state.hoveredGroup === g;
      ctx.fillStyle = isHoverHeader ? "#1c2635" : "#151c27";
      ctx.fillRect(g.x, g.y, g.w, g.headerH);

      // Draw function tiles inside group
      const funcs = g.funcs;
      for (let fi = 0; fi < funcs.length; fi++) {
        const fr = funcs[fi];
        if (fr.x + fr.w < viewX0 || fr.x > viewX1 || fr.y + fr.h < viewY0 || fr.y > viewY1) continue;
        const row = fr.item;
        ctx.fillStyle = tileColor(row);

        const sw = fr.w * state.zoom;
        const sh = fr.h * state.zoom;
        if (sw >= 3 && sh >= 3) {
          const inset = 0.5 * invZoom;
          ctx.fillRect(fr.x + inset, fr.y + inset, Math.max(0.4 * invZoom, fr.w - inset * 2), Math.max(0.4 * invZoom, fr.h - inset * 2));
        } else {
          ctx.fillRect(fr.x, fr.y, fr.w, fr.h);
        }

        if (state.highlightedRva !== null && row[0] === state.highlightedRva) {
          highlightedRect = fr;
        }
      }

      // Outer border around group
      ctx.strokeStyle = isHoverHeader ? "#4fa3ff" : "#253041";
      ctx.lineWidth = invZoom;
      ctx.strokeRect(g.x, g.y, g.w, g.h);

      // Header label text (clipped to header width)
      const screenHeaderW = g.w * state.zoom;
      if (screenHeaderW > 42) {
        ctx.save();
        ctx.beginPath();
        ctx.rect(g.x + 2, g.y, g.w - 4, g.headerH);
        ctx.clip();

        const pctVal =
          state.mode === "symbols"
            ? Math.round((countNamed(g.funcs) / Math.max(1, g.funcs.length)) * 100)
            : Math.round(g.sub.matched_code_pct);
        const label = draftMode() ? `${g.sub.name} · ${fmtInt(g.funcs.length)}` : `${g.sub.name} ${pctVal}%`;

        ctx.font = `600 ${Math.max(9.5, 11.5 * Math.min(1, 1 / Math.sqrt(state.zoom)))}px -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif`;
        ctx.fillStyle = "#e6edf3";
        ctx.textBaseline = "middle";
        const ty = g.y + g.headerH * 0.52;
        ctx.fillText(label, g.x + 6, ty);

        const labelW = ctx.measureText(label).width;
        // Little expand arrow icon "↗"
        if (state.focusSubsys === null && g.w - labelW > 22) {
          ctx.fillStyle = "#8b9bb0";
          ctx.fillText("↗", g.x + 10 + labelW, ty);
        }
        // Low priority badge like the screenshot
        if (g.sub.priority === "low" && g.w - labelW > 170) {
          ctx.fillStyle = "#6e7d91";
          ctx.font = `500 ${Math.max(8.5, 10 * Math.min(1, 1 / Math.sqrt(state.zoom)))}px -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif`;
          ctx.fillText("LOW PRIORITY · NO WORK NEEDED YET", g.x + 26 + labelW, ty);
        }
        ctx.restore();
      }
    }

    // Hovered function crisp white outline
    if (state.hoveredFunc) {
      const fr = state.hoveredFunc;
      ctx.strokeStyle = "#ffffff";
      ctx.lineWidth = 1.6 * invZoom;
      ctx.strokeRect(fr.x, fr.y, fr.w, fr.h);
    }

    // Highlighted search target
    if (highlightedRect) {
      ctx.strokeStyle = "#fbbf24";
      ctx.lineWidth = 2.4 * invZoom;
      ctx.strokeRect(highlightedRect.x - invZoom, highlightedRect.y - invZoom, highlightedRect.w + 2 * invZoom, highlightedRect.h + 2 * invZoom);
      if (now < state.highlightUntil) {
        requestAnimationFrame(render);
      }
    }

    ctx.restore();
  }

  function countNamed(fnRects) {
    let n = 0;
    for (let i = 0; i < fnRects.length; i++) {
      if (fnRects[i].item[4]) n++;
    }
    return n;
  }

  // ---- Hit Testing ----
  function screenToMap(clientX, clientY) {
    const r = el.canvas.getBoundingClientRect();
    const sx = clientX - r.left;
    const sy = clientY - r.top;
    return {
      x: (sx - state.panX) / state.zoom,
      y: (sy - state.panY) / state.zoom,
    };
  }

  function hitTest(mx, my) {
    for (let gi = 0; gi < state.groupBoxes.length; gi++) {
      const g = state.groupBoxes[gi];
      if (mx >= g.x && mx <= g.x + g.w && my >= g.y && my <= g.y + g.h) {
        if (my <= g.y + g.headerH) {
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

  const bands = [
    ["Cleaned exact", STATUS_COLOR[2]], ["Other exact", STATUS_COLOR[1]],
    ["Draft ≥99%", "#facc45"], ["Draft 95–<99%", "#fb923c"],
    ["Draft 80–<95%", "#ab7046"], ["Draft <80%", "#e05c63"],
    ["No compiled draft", "#46556a"], ["Library / SDK", STATUS_COLOR[3]],
  ];
  const draftMode = () => ["coverage", "remaining", "activity"].includes(state.mode);
  function draft(row) {
    const entry = row[3] === 0 && state.report?.drafts[row[0]];
    return entry && entry.target === row[1] ? entry : null;
  }
  function band(row) {
    if (row[3]) return row[3] > 2 ? 7 : 2 - row[3];
    const d = draft(row);
    return !d ? 6 : d.pct >= 99 ? 2 : d.pct >= 95 ? 3 : d.pct >= 80 ? 4 : 5;
  }

  const originalOptions = el.filterSelect.innerHTML;
  function updateFilters() {
    state.filter = "all";
    el.filterSelect.innerHTML = originalOptions;
    if (!draftMode()) return;
    el.filterSelect.innerHTML = '<option value="all">all in view</option>';
    bands.forEach(([label], i) => {
      if (state.mode === "remaining" && (i < 2 || i > 6)) return;
      if (state.mode === "activity" && (i < 2 || i > 5)) return;
      el.filterSelect.add(new Option(label, "band" + i));
    });
  }

  function renderCoverage() {
    const { functions, summary } = state.data;
    const panel = document.getElementById("coverage-panel");
    const activity = state.mode === "activity";
    const remaining = state.mode === "remaining";
    const groups = bands.map(() => ({bytes: 0, count: 0}));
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
        ({bytes: a.bytes + v.bytes, count: a.count + v.count}), {bytes: 0, count: 0});
    }
    const pct = n => (100 * n / summary.game_bytes).toFixed(2) + "%";
    const main = activity ? sum(2, 6) : remaining ? sum(2, 7) : sum(0, 4);
    el.sidebarModeTitle.textContent = activity ? "Draft activity" : remaining ? "Remaining work" : "Reconstruction";
    el.updatedLabel.textContent = "Scan " + new Date(state.report.generated_at).toLocaleDateString();
    el.headlineCodePct.textContent = pct(main.bytes);
    el.headlineCodeAllPct.textContent = fmtBytes(main.bytes);
    el.headlineCodeCaption.textContent = activity ? "of game code has an unpromoted draft" :
      remaining ? "of game code still needs an exact match" : "of game code is exact or has a ≥95% draft";
    el.headlineFuncPct.textContent = (100 * main.count / summary.game_funcs).toFixed(2) + "%";
    el.headlineFuncAllPct.textContent = "";
    el.headlineFuncCaption.textContent = fmtInt(main.count) + " of " + fmtInt(summary.game_funcs) + " functions";
    const line = (label, group, color) => `<div class="coverage-line">
      <span><i style="background:${color}"></i>${label}</span>
      <b>${fmtInt(group.count)}</b><b>${pct(group.bytes)}</b></div>`;
    const header = '<div class="coverage-line"><span>Game code</span><span>Funcs</span><span>Bytes</span></div>';
    panel.innerHTML = header + [["Exact", 2], ["≥99%", 3], ["≥95%", 4], ["Attempted", 6]]
      .map(([name, end]) => line(name, sum(0, end), bands[end - 1][1])).join("") +
      `<p>Weighted similarity <strong>${pct(weighted)}</strong></p>
      <small>Each threshold includes exact matches. Similarity weights the best draft by target size and scores missing drafts zero. It estimates byte similarity only.</small>`;
    if (activity || remaining) {
      panel.innerHTML = activity
        ? "<strong>Recently edited drafts</strong><p>Best variant per address, ordered by file modification time.</p>"
        : "<strong>Closest drafts</strong><p>Ranked by similarity, then target size. All still need verification.</p>";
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
          link.href = URL.createObjectURL(new Blob([lines.join("\r\n")], {type: "text/csv"}));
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
    if (!activity && !remaining) el.legendList.insertAdjacentHTML("beforeend",
      '<small style="color:#bf96f8">Purple library and SDK tiles are excluded.</small>');
  }

  // ---- Sidebar Rendering ----
  function renderSidebar() {
    if (!state.data) return;
    const { meta, summary, functions } = state.data;

    el.updatedLabel.textContent = `Updated ${meta.updated_display || meta.updated_at}`;
    el.metaBinary.textContent = `${meta.binary_name} (${fmtBytes(summary.all_bytes)})`;
    el.metaExpectedCc.textContent = meta.expected_compiler;
    el.metaActiveCc.textContent = meta.active_compiler;

    document.getElementById("sidebar-explainer").hidden = draftMode();
    document.getElementById("coverage-panel").hidden = !draftMode();
    if (draftMode()) return renderCoverage();
    if (state.mode === "matched") {
      el.sidebarModeTitle.textContent = "Matched C++";
      const mainPct = summary.matched_code_pct;
      el.headlineCodePct.textContent = mainPct === 0 || mainPct === 100 ? `${mainPct}%` : `${mainPct.toFixed(2)}%`;
      el.headlineCodeAllPct.textContent = `(${summary.matched_code_all_pct.toFixed(2)}%)`;
      el.headlineCodeCaption.textContent = "of the game's code matches byte for byte";

      const fnPct = summary.matched_funcs_pct;
      el.headlineFuncPct.textContent = fnPct === 0 || fnPct === 100 ? `${fnPct}%` : `${fnPct.toFixed(2)}%`;
      el.headlineFuncAllPct.textContent = `(${summary.matched_funcs_all_pct.toFixed(2)}%)`;
      el.headlineFuncCaption.textContent = `of its functions · ${fmtInt(summary.matched_funcs)} of ${fmtInt(summary.game_funcs)}`;

      // Stacked bar (proportions of all code bytes)
      const barOrder = [2, 1, 3, 4, 0];
      el.stackedBar.innerHTML = "";
      for (const code of barOrder) {
        const w = (summary.bytes_by_status[code] / Math.max(1, summary.all_bytes)) * 100;
        if (w <= 0) continue;
        const seg = document.createElement("div");
        seg.className = "progress-seg";
        seg.style.width = `${w}%`;
        seg.style.background = STATUS_COLOR[code];
        el.stackedBar.appendChild(seg);
      }

      // Legend rows matching reference screenshot
      el.legendList.innerHTML = "";
      for (const item of STATUS_META) {
        const c = item.code;
        const count = summary.count_by_status[c];
        const codePct = summary.pct_game_bytes_by_status[c];
        const funcPct = summary.pct_game_funcs_by_status[c];

        const row = document.createElement("div");
        row.className = "legend-row";
        row.title = `Click to filter: ${item.label}`;
        row.addEventListener("click", () => {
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
                   <div class="legend-funcs">${funcPct.toFixed(2)}% <span>of functions</span></div>`
                : `<div class="legend-not-counted">not counted</div>`
            }
            <div class="legend-count">${fmtInt(count)} functions</div>
          </div>
        `;
        el.legendList.appendChild(row);
      }
    } else {
      // Symbols map mode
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
      el.headlineCodeCaption.textContent = "of binary code already has a resolved symbol";
      el.headlineFuncPct.textContent = `${namedFnPct.toFixed(1)}%`;
      el.headlineFuncAllPct.textContent = "";
      el.headlineFuncCaption.textContent = `of functions · ${fmtInt(namedCount)} of ${fmtInt(functions.length)}`;

      const symItems = [
        { key: "sdk_export", label: "SDK & PE exports", sub: "skyhook-sdk + exports", color: SYM_COLOR.sdk_export },
        { key: "rtti",       label: "RTTI vtables",     sub: "3,015 class vtables",   color: SYM_COLOR.rtti },
        { key: "crt",        label: "CRT startup / dtor", sub: ".CRT$XCU & atexit",   color: SYM_COLOR.crt },
        { key: "iat",        label: "IAT import thunks",sub: "DLL jump stubs",        color: SYM_COLOR.iat },
        { key: "auto",       label: "Unnamed (sub_...)",sub: "needs identification",  color: SYM_COLOR.auto },
      ];

      el.stackedBar.innerHTML = "";
      for (const s of symItems) {
        const w = (bytes[s.key] / Math.max(1, summary.all_bytes)) * 100;
        if (w <= 0) continue;
        const seg = document.createElement("div");
        seg.className = "progress-seg";
        seg.style.width = `${w}%`;
        seg.style.background = s.color;
        el.stackedBar.appendChild(seg);
      }

      el.legendList.innerHTML = "";
      for (const s of symItems) {
        const bp = ((bytes[s.key] / Math.max(1, summary.all_bytes)) * 100).toFixed(2);
        const row = document.createElement("div");
        row.className = "legend-row";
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
            <div class="legend-count">${fmtInt(counts[s.key])} functions</div>
          </div>
        `;
        el.legendList.appendChild(row);
      }
    }
  }

  // ---- Focus Subsystem ----
  function setFocusSubsys(subIdx) {
    state.focusSubsys = subIdx;
    resetView();
    if (subIdx === null) {
      el.focusBanner.classList.add("hidden");
      el.backBtn.disabled = true;
    } else {
      const sub = state.data.subsystems[subIdx];
      el.focusBannerTitle.textContent = `${sub.name} — ${sub.description}`;
      el.focusBannerStats.textContent = `${fmtInt(sub.total_funcs)} functions · ${fmtBytes(sub.total_bytes)} · ${sub.matched_code_pct.toFixed(2)}% matched`;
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
    const maxPanX = 0;
    const minPanX = state.mapWidth * (1 - state.zoom);
    const maxPanY = 0;
    const minPanY = state.mapHeight * (1 - state.zoom);
    state.panX = Math.min(maxPanX, Math.max(minPanX, state.panX));
    state.panY = Math.min(maxPanY, Math.max(minPanY, state.panY));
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
      <span class="badge">${sub.name}</span>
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
        d.hints?.length ? "Possible causes · " + d.hints.join(", ") : "",
        d.offsets.length ? "First differing offsets " + d.offsets.map(n => "+0x" + n.toString(16)).join(", ") : "",
        "Best draft modified " + new Date(d.updated * 1000).toLocaleString(),
      ].filter(Boolean).join("\n");
    }
    const safeSym = name.replace(/[^A-Za-z0-9_]/g, "_");
    el.inspStub.textContent =
      `// @decomp va=${va} symbol=${safeSym} status=matched name=${name} subsys=${sub.id}\n` +
      `extern "C" DECOMP_NOINLINE void ${safeSym}()\n{\n    // TODO: implement (${sz} bytes)\n}`;

    // Populate override form
    el.ovName.value = name;
    el.ovSubsys.innerHTML = state.data.subsystems
      .map((s) => `<option value="${s.id}" ${s.id === sub.id ? "selected" : ""}>${s.name}</option>`)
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
      const d = await resp.json();
      if (state.selectedFunc !== row) return;
      if (d.strings && d.strings.length) {
        el.inspStringsWrap.classList.remove("hidden");
        el.inspStrings.innerHTML = d.strings
          .slice(0, 12)
          .map((s) => `<div class="str-chip">${escapeHtml(s)}</div>`)
          .join("");
      }
      el.inspDisasmCount.textContent = `${d.instructions.length}${d.truncated_insns ? "+" : ""} insns`;
      el.inspDisasm.textContent = (d.draft_diff ? d.draft_diff + "\n\nTarget instructions\n" : "") + d.instructions
        .map((ins) => {
          const cmt = ins.comment ? `  ; ${ins.comment}` : "";
          return `${ins.off.padStart(6)}  ${ins.mnemonic.padEnd(8)} ${ins.op_str}${cmt}`;
        })
        .join("\n");
    } catch (err) {
      el.inspDisasm.textContent =
        "Live disassembly unavailable (run via `python tools/serve_dashboard.py` to enable /api/disasm).";
    }
  }

  function escapeHtml(s) {
    return s.replace(/[&<>"']/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c]));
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
      .map(
        (row, idx) => `
      <div class="search-item" data-idx="${idx}">
        <div class="search-item-main">
          <div class="search-item-name">${escapeHtml(funcName(row))}</div>
          <div class="search-item-sub">${vaHex(row[0])} · ${fmtBytes(row[1])} · ${subs[row[2]].name}</div>
        </div>
        <span class="search-dot" style="background:${tileColor(row)}"></span>
      </div>`
      )
      .join("");
    el.searchResults.classList.remove("hidden");

    el.searchResults.querySelectorAll(".search-item").forEach((node) => {
      node.addEventListener("click", () => {
        const row = hits[Number(node.dataset.idx)];
        el.searchResults.classList.add("hidden");
        state.highlightedRva = row[0];
        state.highlightUntil = performance.now() + 5000;
        if (state.focusSubsys !== null && state.focusSubsys !== row[2]) {
          setFocusSubsys(row[2]);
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
      state.hoveredGroup = hit.group;
      el.canvas.style.cursor = "pointer";
      const s = hit.group.sub;
      el.tooltip.innerHTML = `
        <div class="tt-name">${escapeHtml(s.name)}</div>
        <div class="tt-row"><span>Functions</span><span>${fmtInt(s.total_funcs)}</span></div>
        <div class="tt-row"><span>Total size</span><span>${fmtBytes(s.total_bytes)}</span></div>
        <div class="tt-row"><span>Matched</span><span>${s.matched_code_pct.toFixed(2)}%</span></div>
        <div class="tt-row"><span>Action</span><span>Click to zoom in ↗</span></div>
      `;
      positionTooltip(e.clientX, e.clientY);
      render();
      return;
    }

    if (hit.type === "func") {
      state.hoveredGroup = null;
      const changed = state.hoveredFunc !== hit.funcRect;
      state.hoveredFunc = hit.funcRect;
      el.canvas.style.cursor = "pointer";
      const row = hit.funcRect.item;
      const sub = hit.group.sub;
      el.tooltip.innerHTML = `
        <div class="tt-name">${escapeHtml(funcName(row))}</div>
        <div class="tt-row"><span>Address</span><span>${vaHex(row[0])}</span></div>
        <div class="tt-row"><span>Size</span><span>${fmtInt(row[1])} B</span></div>
        <div class="tt-row"><span>Subsystem</span><span>${escapeHtml(sub.name)}</span></div>
        <div class="tt-row"><span>Status</span><span>${draft(row) ? draft(row).pct.toFixed(2) + "% draft" : STATUS_NAME[row[3]]}</span></div>
        ${row[5] ? `<div class="tt-row"><span>Source</span><span>${escapeHtml(row[5])}</span></div>` : ""}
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
      setFocusSubsys(state.focusSubsys === hit.group.subIdx ? null : hit.group.subIdx);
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
      setFocusSubsys(null);
    });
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
  el.backBtn.addEventListener("click", () => setFocusSubsys(null));
  el.focusBackBtn.addEventListener("click", () => setFocusSubsys(null));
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
      showToast("Start via `python decomp/tools/serve_dashboard.py` to run Verify from browser.");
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
      } else if (state.focusSubsys !== null) {
        setFocusSubsys(null);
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
        .then(r => r.ok ? r.json() : null).catch(() => null);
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
