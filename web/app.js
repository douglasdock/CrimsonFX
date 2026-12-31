"use strict";
/* Prism5 Browser Configurator (ES6-safe for PS5 WebKit, Mobile & Desktop) */
/* CrimsonFX: o texto da pagina e escrito em ingles; em portugues, cada texto e trocado antes de aparecer.
 * A lingua vem do console (hw.lang) ate a pessoa escolher EN ou PT. */
(function () {
  "use strict";
  var D = {
    "Connecting": "Conectando",
    "Safe Reset (OFF)": "Desligar tudo (OFF)",
    "Turn Off": "Desligar",
    "Refresh": "Atualizar",
    "Report (.json)": "Relatório (.json)",
    "Game": "Jogo",
    "Frame Rate": "FPS",
    "Temperature": "Temperatura",
    "GPU Timing": "Tempo da GPU",
    "Memory & Console": "Memória e console",
    "Idle": "Parado",
    "Diet ON": "Dieta ligada",
    "Waiting for game": "Esperando o jogo",
    "Waiting for the game...": "Esperando o jogo...",
    "No game running": "Nenhum jogo aberto",
    "On the TV": "Na TV",
    "Native pacing": "Ritmo original",
    "FPS unavailable": "FPS indisponível",
    "Resolution": "Resolução",
    "Set the game to Balanced and wait 5 seconds": "Coloque o jogo em Equilibrado e espere 5 segundos",
    "Choose the resolution and press Apply": "Escolha a resolução e toque em Aplicar",
    "In the game menu, switch to Performance": "No menu do jogo, troque para Desempenho",
    "Game original": "Jogo original",
    "Smoothest": "Mais fluido",
    "Sharpest": "Mais nítido",
    "Apply": "Aplicar",
    "Revert": "Desfazer",
    "Synced": "Sincronizado",
    "Not applied yet": "Falta aplicar",
    "OFF": "Desligado",
    "Off": "Desligado",
    "Auto": "Auto",
    "This game version is not supported. Nothing was changed.": "Esta versão do jogo não é suportada. Nada foi alterado.",
    "The game could not be restored. Close it and restart the PS5.": "Não consegui voltar o jogo ao original. Feche o jogo e reinicie o PS5.",
    "Game found, loading...": "Jogo encontrado, carregando...",
    "Game original, nothing changed (Balanced). Generators unlocked.": "Original do jogo, nada alterado (Equilibrado). Geradores liberados.",
    "Game original, nothing changed (Quality). Generators unlocked.": "Original do jogo, nada alterado (Qualidade). Geradores liberados.",
    "An older change was cleaned up. Go to Quality, then back to Balanced.": "Uma mudança antiga foi limpa. Vá para Qualidade e volte para Equilibrado.",
    "Time ran out, so it was turned off. Go to Quality, then back to Balanced.": "Passou o tempo e foi desligado. Vá para Qualidade e volte para Equilibrado.",
    "The change failed and was undone. Set the game to Balanced to try again.": "A troca falhou e foi desfeita. Coloque em Equilibrado para tentar de novo.",
    "Off. Switch the graphics mode in the game menu to go back to normal.": "Desligado. Troque o modo gráfico no menu do jogo para voltar ao normal.",
    "To change the resolution, turn the generator OFF first.": "Para mudar a resolução, desligue o gerador primeiro.",
    "Unlocks a few seconds after the generator is OFF.": "Libera alguns segundos depois de desligar o gerador.",
    "Frame Generation": "Gerador de quadros",
    "Optical flow": "Fluxo óptico",
    "Uses your own pack": "Usa o seu arquivo",
    "Multiplier": "Multiplicador",
    "pace generated frames": "regula os quadros gerados",
    "HUD Protection": "Proteger o HUD",
    "Edge polish": "Polir bordas",
    "FSR 3.1 only: cleaner edges and texts when the camera turns": "só no FSR 3.1: bordas e textos mais limpos ao girar a câmera",
    "resolution OFF": "resolução desligada",
    "options": "opções",
    "Make your LSFG 4 file (needs your own copy of Lossless Scaling)": "Gerar o seu arquivo do LSFG 4 (precisa ter o seu próprio Lossless Scaling)",
    "ON": "Ligado",
    "Metrics on the TV": "Métricas na TV",
    "Clean picture": "Imagem limpa",
    "A small line on the game": "Uma linha pequena no jogo",
    "Position": "Posição",
    "Top left": "Em cima, à esquerda",
    "Top right": "Em cima, à direita",
    "Bottom left": "Embaixo, à esquerda",
    "Bottom right": "Embaixo, à direita",
    "on the TV, then real + generated": "o da TV, depois reais + gerados",
    "Temperatures": "Temperaturas",
    "CPU and SoC": "CPU e SoC",
    "Output resolution": "Resolução de saída",
    "Large text": "Letra grande",
    "Chosen. It shows on the TV when a generator is ON.": "Escolhido. Aparece na TV quando um gerador estiver ligado.",
    "On, together with the generator": "Ligado, junto com o gerador",
    "Press Apply to use these choices": "Toque em Aplicar para usar estas escolhas",
    "keep static details stable": "mantém menus e textos estáveis",
    "not supported for LSFG 4 · saved for other generators": "não funciona no LSFG 4, fica salvo para os outros",
    "Force 120 Hz": "Forçar 120 Hz",
    "relaunch game to revert to 60 Hz": "reabra o jogo para voltar a 60 Hz",
    "Low Latency": "Baixa latência",
    "FSR FG only, skip late generated frames sooner": "só no FSR, descarta antes os quadros atrasados",
    "LSFG 4: HUD Protection is not supported by the verified graph pack. The saved HUD Protection setting is preserved for other generators.": "LSFG 4: a proteção do HUD não funciona com esse arquivo. A sua escolha continua salva para os outros geradores.",
    "HDMI Scanout: standby": "Saída de vídeo: em espera",
    "The game has not handed over its frames yet. Open the PS5 Settings, Screen and Video, switch HDR once, then return to the game. You can switch it back afterwards.": "O jogo ainda não entregou os quadros. Abra Configurações do PS5, Tela e vídeo, troque o HDR uma vez e volte ao jogo. Depois você pode deixar o HDR como estava.",
    "Generators unlock when 1440p or 4K is working.": "Os geradores liberam quando 1440p ou 4K estiver funcionando.",
    "Look for files again": "Procurar de novo",
    "Folder checked": "Pasta conferida",
    "Game original, nothing changed (Performance, 1080p). Generators unlocked.": "Original do jogo, nada alterado (Desempenho, 1080p). Geradores liberados.",
    "Game original, nothing changed (Performance, 4K). Generators unlocked.": "Original do jogo, nada alterado (Desempenho, 4K). Geradores liberados.",
    "Wait 5 seconds in any graphics mode of the game to unlock the generators.": "Espere 5 segundos em qualquer modo gráfico do jogo para liberar os geradores.",
    "to use it, leave the resolution OFF and set the game to Performance": "para usar, deixe a resolução desligada e o jogo em Desempenho",
    "Turn on 1440p": "Ligar 1440p",
    "Turn on 4K": "Ligar 4K",
    "Free memory shows with a generator ON": "A memória livre aparece com um gerador ligado",
    "Wait 5 seconds in the game, then choose the generator.": "Espere 5 segundos no jogo e depois escolha o gerador.",
    "Game original": "Original do jogo",
    "The file must be the same size as the resolution above. CrimsonFX picks it for you.": "O arquivo precisa ser do mesmo tamanho da resolução escolhida acima. O CrimsonFX escolhe para você.",
    "Kept for other resolutions": "Guardados para outras resoluções",
    "not used by CrimsonFX": "não é usado pelo CrimsonFX",
    "Send file": "Enviar arquivo",
    "File sent": "Arquivo enviado",
    "To change the file, turn LSFG 4 OFF first.": "Para trocar o arquivo, desligue o LSFG 4 primeiro.",
    "Auto uses the right file for each resolution.": "O Auto usa o arquivo certo para cada resolução.",
    "No files yet. Make yours with the ps5-fgng builder, then send it here.": "Nenhum arquivo ainda. Gere o seu na página do ps5-fgng e envie aqui.",
    "Choose a .ngp file of up to 640 KB": "Escolha um arquivo .ngp de até 640 KB",
    "Turn LSFG 4 off before changing its file.": "Desligue o LSFG 4 antes de trocar o arquivo.",
    "This file does not fit the resolution in use.": "Este arquivo não serve para a resolução em uso.",
    "The file could not be saved. Files up to 640 KB.": "Não consegui salvar o arquivo. O limite é 640 KB.",
    "Fan": "Ventoinha",
    "Cooler": "Mais frio",
    "Warmer": "Mais quente",
    "Auto: controlled by the console": "Auto: controlado pelo console",
    "Too hot, so the fan went back to Auto": "Esquentou demais, a ventoinha voltou para o Auto",
    "The console refused the change, so the fan is on Auto": "O console recusou a mudança, a ventoinha está no Auto",
    "The fan speeds up when the console reaches this temperature. It goes back to Auto when CrimsonFX is turned off.": "A ventoinha acelera quando o console chega a esta temperatura. Volta para o Auto quando o CrimsonFX é desligado.",
    "Apply (hotter than default)": "Aplicar (mais quente que o padrão)",
    "Fan: Auto": "Ventoinha: Auto",
    "Performance Manager": "Desempenho",
    "Manual": "Manual",
    "Budget alerts": "Avisos de desempenho",
    "this game and tab only": "só neste jogo e nesta aba",
    "Target real FPS": "FPS real desejado",
    "Upscaler GPU budget (ms)": "Limite da GPU (ms)",
    "Alerts only. Zero disables the GPU limit. Quality, FG and HDMI stay manual.": "Só avisa. Zero desliga o limite da GPU. Nada é mudado sozinho.",
    "Up to 63 sampled frame intervals. 1% low is estimated from p99. Missing samples and partial capture cannot establish latency. GPU times are last available totals.": "Até 63 intervalos de quadro. O 1% mais baixo é estimado. Os tempos da GPU são os últimos medidos.",
    "Monitoring": "Monitorando",
    "No generated frames measured": "Nenhum quadro gerado medido",
    "Generators unlocked in 1080p. 4K is saved: turn the generator OFF and go to Balanced to use it.": "Geradores liberados em 1080p. O 4K está guardado: desligue o gerador e vá para o Equilibrado para usar.",
    "Generators unlocked in 4K. 4K is saved: turn the generator OFF and go to Balanced to use it.": "Geradores liberados em 4K. O 4K está guardado: desligue o gerador e vá para o Equilibrado para usar.",
    "Generators unlocked in 1080p. 1440p is saved: turn the generator OFF and go to Balanced to use it.": "Geradores liberados em 1080p. O 1440p está guardado: desligue o gerador e vá para o Equilibrado para usar.",
    "Generators unlocked in 4K. 1440p is saved: turn the generator OFF and go to Balanced to use it.": "Geradores liberados em 4K. O 1440p está guardado: desligue o gerador e vá para o Equilibrado para usar.",
    "The game's own motion": "Movimento do próprio jogo",
    "Report": "Relatório",
    "This session": "Esta sessão",
    "View full report": "Ver relatório completo",
    "Copy": "Copiar",
    "Download Report": "Baixar relatório",
    "Press View full report to load it here.": "Toque em Ver relatório completo para abrir aqui.",
    "Report copied": "Relatório copiado",
    "Generator": "Gerador",
    "Real / generated FPS": "FPS real / gerado",
    "Average / lowest FPS in this mode": "FPS médio / mínimo neste modo",
    "Highest temperature": "Temperatura máxima",
    "Free memory": "Memória livre",
    "LSFG 4 file": "Arquivo do LSFG 4",
    "Not found": "Não encontrado",
    "Version": "Versão",
    "Diagnostics & Logs": "Diagnóstico e registros",
    "Logs": "Registros",
    "Log Level": "Nível",
    "All": "Todos",
    "Info": "Info",
    "Warn": "Avisos",
    "Error": "Erros",
    "Pause": "Pausar",
    "Resume": "Continuar",
    "Open this section to load logs.": "Abra esta seção para carregar os registros.",
    "(no matching log entries)": "(nenhum registro desse tipo)",
    "Logs copied": "Registros copiados",
    "Advanced / Dev": "Avançado",
    "Telemetry Graphs": "Gráficos",
    "60-sample rolling history": "Últimas 60 medições",
    "Clear": "Limpar",
    "Frame Rate (FPS)": "FPS",
    "Timing (ms)": "Tempo (ms)",
    "Real": "Real",
    "Total": "Total",
    "Frame": "Quadro",
    "Reset History": "Limpar histórico",
    "Refreshed": "Atualizado",
    "Reverted unsaved changes": "Alterações desfeitas",
    "Settings applied": "Aplicado",
    "Settings not loaded yet — wait for connection before applying": "Ainda carregando. Espere a conexão antes de aplicar",
    "Syncing settings for active game — try again": "Sincronizando. Tente de novo",
    "Safe Reset: Upscaler & FG set to OFF": "Gerador desligado",
    "Close the game to turn off CrimsonFX": "Feche o jogo para desligar o CrimsonFX",
    "Turn off CrimsonFX? To use it again, send the ELF.": "Desligar o CrimsonFX? Para usar de novo, envie a ELF.",
    "CrimsonFX is off. Send the ELF again to use it.": "CrimsonFX desligado. Envie a ELF de novo para usar.",
    "Wait 5 seconds in the game first, then choose the generator.": "Espere 5 segundos no jogo antes de escolher o gerador.",
    "Turn frame generation off before changing the resolution.": "Desligue o gerador antes de mudar a resolução.",
    "Turn frame generation off and wait 5 seconds, then change the resolution.": "Desligue o gerador, espere 5 segundos e mude a resolução.",
    "Fan: choose Auto or 55 to 85.": "Ventoinha: escolha Auto ou de 55 a 85.",
    "CrimsonFX 12. Unofficial, not affiliated with Pearl Abyss. Based on Prism5 by HSgod, MOTION method by Sword (ps5-fgng), with sensor and fan code from PrefBar by X1NONs. GPL-3.0.": "CrimsonFX 12. Não oficial, sem ligação com a Pearl Abyss. Baseado no Prism5, do HSgod, método do MOTION do Sword (ps5-fgng), com sensores e ventoinha do PrefBar, do X1NONs. GPL-3.0."
    };
  var R = [["^(\\S+) is ready\\. Go to Balanced, then back to Performance: (\\d+) s left$", "$1 pronto. Vá para Equilibrado e depois volte para Desempenho: faltam $2 s"], ["^fan (\\d+.C)$", "ventoinha $1"], ["^Connected :(\\d+)$", "Conectado :$1"], ["^Working: (\\d+x\\d+) to (\\d+x\\d+)$", "Funcionando: $1 para $2"], ["^Performance, game original: (\\d+x\\d+) to (\\d+x\\d+)$", "Desempenho, original do jogo: $1 para $2"], ["^Balanced, game original: (\\d+x\\d+) to (\\d+x\\d+)$", "Equilibrado, original do jogo: $1 para $2"], ["^Quality, game original: (\\d+x\\d+) to (\\d+x\\d+)$", "Qualidade, original do jogo: $1 para $2"], ["^Image: (\\d+x\\d+) to (\\d+x\\d+)$", "Imagem: $1 para $2"], ["^(CrimsonFX \\S+): (\\d+x\\d+) to (\\d+x\\d+)$", "$1: $2 para $3"], ["^(\\S+) is ready\\. Switch to Performance in the game menu: (\\d+) s left$", "$1 pronto. Troque para Desempenho no menu do jogo: faltam $2 s"], ["^(\\S+) is paused: the game left Performance\\. Generator turned off\\.$", "$1 em pausa: o jogo saiu do Desempenho. Gerador desligado."], ["^Working: speeds up at (.+)$", "Funcionando: acelera em $1"], ["^Applying (.+)$", "Aplicando $1"], ["^Fan: (.+)$", "Ventoinha: $1"], ["^No LSFG 4 file for (\\S+) yet\\. Send one below, or use FSR 3\\.1 FG\\.$", "Ainda não há arquivo do LSFG 4 para $1. Envie um abaixo ou use o FSR 3.1 FG."], ["^(\\S+) chosen\\. Now open the game in Balanced$", "$1 escolhido. Agora abra o jogo em Equilibrado"], ["^(\\S+) chosen\\. Now set the game to Balanced and wait 5 seconds$", "$1 escolhido. Agora coloque o jogo em Equilibrado e espere 5 segundos"], ["^to use it, change the resolution to (\\S+)$", "para usar, mude a resolução para $1"], ["^Almost off: the picture is still (\\S+)\\. Switch the graphics mode in the game menu\\.$", "Quase desligado: a imagem ainda está em $1. Troque o modo gráfico no menu do jogo."], ["^In use: (.+)$", "Em uso: $1"], ["^Not recognized: (\\d+)\\. Use files made for 1440p or 4K with Lossless Scaling 3\\.3\\.0\\.0\\.$", "Não reconhecidos: $1. Use arquivos de 1440p ou 4K gerados com o Lossless Scaling 3.3.0.0."], ["^Real ([\\d.]+) . Gen ([\\d.]+)$", "Real $1, gerado $2"], ["^(\\d+) MiB free$", "$1 MiB livres"], ["^(.*)Game buffer (.*)$", "$1Imagem do jogo $2"]].map(function (r) { return [new RegExp(r[0]), r[1]]; });
  var lang = "en", orig = typeof WeakMap === "function" ? new WeakMap() : null, chosen = false;
  function tr(t) {
    var k = t.trim(), v = null, i;
    if (!k || lang !== "pt") return t;
    if (Object.prototype.hasOwnProperty.call(D, k)) v = D[k];
    for (i = 0; v === null && i < R.length; i++) if (R[i][0].test(k)) v = k.replace(R[i][0], R[i][1]);
    return v === null ? t : t.replace(k, function () { return v; });
  }
  function node(n) {
    var o = orig.get(n), p = n.parentNode, t;
    if (!p || p.nodeName === "SCRIPT" || p.nodeName === "TEXTAREA" || p.id === "log-output" || p.id === "rep-full") return;
    if (!o || n.nodeValue !== o.shown) o = { en: n.nodeValue, shown: n.nodeValue };
    t = tr(o.en);
    o.shown = t;
    orig.set(n, o);
    if (n.nodeValue !== t) n.nodeValue = t;
  }
  function walk(root) {
    if (root.nodeType === 3) { node(root); return; }
    if (root.nodeType !== 1) return;
    var w = document.createTreeWalker(root, 4), n;
    while ((n = w.nextNode())) node(n);
  }
  function setLang(l) {
    lang = l === "pt" ? "pt" : "en";
    document.documentElement.lang = lang === "pt" ? "pt-BR" : "en";
    walk(document.body);
    Array.prototype.forEach.call(document.querySelectorAll("[data-lang]"), function (b) {
      b.classList.toggle("active", b.getAttribute("data-lang") === lang);
    });
  }
  if (typeof window === "undefined" || typeof MutationObserver !== "function" || !orig) return;
  window.cfxT = tr;
  /* a escolha tambem vai para o PS5, para os avisos na TV sairem na mesma lingua */
  var told = "";
  function tell() {
    told = lang;
    try { fetch("/api/lang", { method: "POST", body: lang }).catch(function () { told = ""; }); } catch (e) { told = ""; }
  }
  window.cfxLang = function (l) {
    if (!chosen) { if ((l === "pt" || l === "en") && l !== lang) setLang(l); return; }
    if (l !== lang && told !== lang) tell();
  };
  new MutationObserver(function (list) {
    list.forEach(function (m) {
      if (m.type === "characterData") node(m.target);
      else Array.prototype.forEach.call(m.addedNodes, walk);
    });
  }).observe(document.body, { childList: true, characterData: true, subtree: true });
  var saved = null;
  try { saved = localStorage.getItem("crimsonfx_lang"); } catch (e) { saved = null; }
  chosen = saved === "pt" || saved === "en";
  setLang(chosen ? saved : (/^pt/i.test(navigator.language || "") ? "pt" : "en"));
  document.addEventListener("click", function (e) {
    var l = e.target && e.target.getAttribute && e.target.getAttribute("data-lang");
    if (!l) return;
    chosen = true;
    try { localStorage.setItem("crimsonfx_lang", l); } catch (err) { chosen = true; }
    setLang(l);
    tell();
  });
})();

(function () {
  var MAX_GRAPH_SAMPLES = 60;
  var state = {
    config: null,
    configLoaded: false,
    configGeneration: null,
    configTitleId: "",
    configContextKey: "",
    configReqSeq: 0,
    configAppliedSeq: 0,
    configSyncInFlight: false,
    configSyncSeq: 0,
    configSyncPending: false,
    saveInFlight: false,
    editVersion: 0,
    pendingSave: null,
    pendingRevert: null,
    status: null,
    statusReqSeq: 0,
    statusAppliedSeq: 0,
    statusInFlight: false,
    statusAbortCtrl: null,
    lastStatusOkMs: 0,
    wasOffline: false,
    dirty: false,
    drsFixedMode: false,
    logPaused: false,
    logFilter: "ALL",
    lastLogs: [],
    lastProbeIni: "",
    lastTitleId: "",
    probePolling: false,
    graphsPaused: false,
    telemetryHistory: [],
    backends: [],
    uploadingPack: false,
    uiUpscalerMode: "fsr31",
    dlssPreset: "dlss_e",
    dlssManagerOpen: false,
    autoDiag: null,
    autoDiagLoaded: false,
    autoDiagKey: "",
    autoDiagInFlightKey: ""
  };

  function closestAttr(target, attr) {
    var el = target && target.nodeType === 1 ? target : (target ? target.parentElement : null);
    while (el && el !== document) {
      if (el.hasAttribute && el.hasAttribute(attr)) return el;
      el = el.parentElement;
    }
    return null;
  }

  function $(id) { return document.getElementById(id); }

  function clearChildren(el) {
    if (!el) return;
    while (el.firstChild) el.removeChild(el.firstChild);
  }

  function showToast(msg, kind) {
    var el = $("toast");
    if (!el) return;
    el.textContent = msg;
    el.className = "toast" + (kind ? " " + kind : "");
    clearTimeout(el._t);
    el._t = setTimeout(function () { el.className = "toast hidden"; }, 3200);
  }

  function updateConfigActionLocks() {
    var blocked = (!state.configLoaded || !state.config || state.configSyncInFlight || state.saveInFlight);
    var ids = ["btn-apply-cfg", "btn-reset-history", "btn-drs-apply"];
    for (var i = 0; i < ids.length; i++) {
      var el = $(ids[i]);
      if (el) el.disabled = blocked;
    }
  }

  function setDirty(flag, keepEditVersion) {
    state.dirty = !!flag;
    if (state.dirty && !keepEditVersion) state.editVersion = (state.editVersion || 0) + 1;
    if (!state.dirty) state.configSyncPending = false;
    var wrap = $("dirty-state");
    var el = $("dirty-indicator");
    if (wrap) wrap.className = "dirty-state" + (state.dirty ? " dirty" : "");
    if (el) {
      if (state.dirty && state.configSyncPending) {
        el.textContent = "Not applied yet (game/config changed \u2014 Revert to sync)";
      } else {
        el.textContent = state.dirty ? "Not applied yet" : "Synced";
      }
    }
    updateSectionSummaries();
    if (typeof renderPending === "function" && $("dirty-parts")) renderPending();
  }

  function apiFetch(url, opts) {
    opts = opts || {};
    var timeoutMs = (typeof opts.timeoutMs === "number" && opts.timeoutMs > 0) ? opts.timeoutMs : 5000;
    var reqOpts = { cache: "no-store" };
    for (var k in opts) {
      if (Object.prototype.hasOwnProperty.call(opts, k) && k !== "timeoutMs" && k !== "abortCtrl") {
        reqOpts[k] = opts[k];
      }
    }
    var ctrl = opts.abortCtrl || null;
    if (!ctrl && typeof AbortController === "function") {
      try { ctrl = new AbortController(); } catch (e) { ctrl = null; }
    }
    if (ctrl && ctrl.signal && !reqOpts.signal) {
      reqOpts.signal = ctrl.signal;
    }
    var timerId = null;
    var timedOut = false;
    var timeoutPromise = new Promise(function (_resolve, reject) {
      timerId = setTimeout(function () {
        timedOut = true;
        if (ctrl && typeof ctrl.abort === "function") {
          try { ctrl.abort(); } catch (e) {}
        }
        var terr = new Error("Request timeout");
        terr.code = "TIMEOUT";
        reject(terr);
      }, timeoutMs);
    });
    var fetchPromise = fetch(url, reqOpts).then(function (r) {
      return r.text().then(function (txt) {
        var data = null;
        var parsedOk = false;
        try {
          data = JSON.parse(txt);
          parsedOk = (data !== null && typeof data === "object");
        } catch (e) {
          parsedOk = false;
        }
        if (!r.ok) {
          var errMsg = (parsedOk && data.error) ? String(data.error) : ("HTTP " + r.status);
          var httpErr = new Error(errMsg);
          httpErr.status = r.status;
          throw httpErr;
        }
        if (!parsedOk) {
          var parseErr = new Error("Invalid JSON response");
          parseErr.status = r.status;
          throw parseErr;
        }
        if (data.ok === false) {
          var appErr = new Error(data.error ? String(data.error) : ("Request failed (HTTP " + r.status + ")"));
          appErr.status = r.status;
          throw appErr;
        }
        return data;
      });
    }, function (err) {
      if (timedOut) {
        var terr = new Error("Request timeout");
        terr.code = "TIMEOUT";
        throw terr;
      }
      throw err;
    });
    return Promise.race([fetchPromise, timeoutPromise]).then(function (val) {
      if (timerId !== null) clearTimeout(timerId);
      return val;
    }, function (err) {
      if (timerId !== null) clearTimeout(timerId);
      throw err;
    });
  }

  function setActiveButtons(containerId, attr, val) {
    var box = $(containerId);
    if (!box) return;
    var btns = box.querySelectorAll("[" + attr + "]");
    for (var i = 0; i < btns.length; i++) {
      var match = btns[i].getAttribute(attr) === String(val);
      if (match) btns[i].classList.add("active");
      else btns[i].classList.remove("active");
    }
  }

  function fmtNum(v, dec) {
    if (typeof v !== "number" || !isFinite(v)) return "0";
    return v.toFixed(dec);
  }

  function isDetailsOpen(id) {
    var el = $(id);
    return !!(el && el.open);
  }

  /* ---------------- 60-Sample Canvas Telemetry Graphs (Warm Studio Palette) ---------------- */
  function seriesStats(arr, key) {
    if (!arr.length) return null;
    var mn = arr[0][key];
    var mx = arr[0][key];
    var sum = 0;
    for (var i = 0; i < arr.length; i++) {
      var v = arr[i][key];
      if (v < mn) mn = v;
      if (v > mx) mx = v;
      sum += v;
    }
    return { min: mn, avg: sum / arr.length, max: mx };
  }

  function renderSparkCanvas(canvasId, samples, seriesList, cfg) {
    var canvas = $(canvasId);
    if (!canvas || !canvas.getContext) return;
    var parent = canvas.parentElement;
    var cssW = (parent && parent.clientWidth) ? parent.clientWidth : 0;
    var cssH = 144;
    if (cssW < 80) return;
    var dpr = window.devicePixelRatio || 1;
    if (dpr > 2) dpr = 2;
    if (dpr < 1) dpr = 1;
    var targetW = Math.round(cssW * dpr);
    var targetH = Math.round(cssH * dpr);
    if (canvas.width !== targetW || canvas.height !== targetH) {
      canvas.width = targetW;
      canvas.height = targetH;
    }
    var ctx = canvas.getContext("2d");
    if (!ctx) return;

    ctx.save();
    ctx.scale(dpr, dpr);

    var padL = 36;
    var padR = 10;
    var padT = 12;
    var padB = 18;
    var plotW = cssW - padL - padR;
    var plotH = cssH - padT - padB;

    ctx.fillStyle = "#111110";
    ctx.fillRect(0, 0, cssW, cssH);

    var peak = cfg.minMaxVal || 60;
    for (var i = 0; i < samples.length; i++) {
      for (var s = 0; s < seriesList.length; s++) {
        var v = samples[i][seriesList[s].key];
        if (v > peak) peak = v;
      }
    }
    var yMax = Math.ceil(peak / cfg.step) * cfg.step;
    if (yMax < cfg.minMaxVal) yMax = cfg.minMaxVal;

    ctx.font = "10px ui-monospace, SFMono-Regular, Menlo, Consolas, monospace";
    ctx.textAlign = "right";
    ctx.textBaseline = "middle";
    var ticks = 4;
    for (var t = 0; t <= ticks; t++) {
      var frac = t / ticks;
      var val = yMax * (1 - frac);
      var y = padT + plotH * frac;
      ctx.strokeStyle = (t === ticks) ? "#3a3a35" : "#22221f";
      ctx.lineWidth = 1;
      ctx.beginPath();
      ctx.moveTo(padL, Math.round(y) + 0.5);
      ctx.lineTo(cssW - padR, Math.round(y) + 0.5);
      ctx.stroke();

      ctx.fillStyle = "#8a887e";
      ctx.fillText(cfg.decimals > 0 ? val.toFixed(cfg.decimals) : String(Math.round(val)), padL - 5, y);
    }

    if (cfg.refs && cfg.refs.length) {
      for (var r = 0; r < cfg.refs.length; r++) {
        var rv = cfg.refs[r];
        if (rv > 0 && rv < yMax * 0.96) {
          var ry = padT + plotH * (1 - rv / yMax);
          ctx.save();
          ctx.strokeStyle = "rgba(156,154,144,0.22)";
          if (ctx.setLineDash) ctx.setLineDash([4, 4]);
          ctx.beginPath();
          ctx.moveTo(padL, Math.round(ry) + 0.5);
          ctx.lineTo(cssW - padR, Math.round(ry) + 0.5);
          ctx.stroke();
          ctx.restore();
        }
      }
    }

    if (!samples.length) {
      ctx.fillStyle = "#7c7a70";
      ctx.textAlign = "center";
      ctx.textBaseline = "middle";
      ctx.fillText("Waiting for telemetry samples...", padL + plotW / 2, padT + plotH / 2);
      ctx.restore();
      return;
    }

    var n = samples.length;
    var span = MAX_GRAPH_SAMPLES - 1;
    var startSlot = MAX_GRAPH_SAMPLES - n;

    for (var si = 0; si < seriesList.length; si++) {
      var ser = seriesList[si];
      ctx.save();
      ctx.strokeStyle = ser.color;
      ctx.lineWidth = ser.width || 2;
      ctx.lineJoin = "round";
      ctx.lineCap = "round";
      if (ser.dashed && ctx.setLineDash) ctx.setLineDash([5, 3]);
      ctx.beginPath();
      for (var k = 0; k < n; k++) {
        var xv = padL + ((startSlot + k) / span) * plotW;
        var yv = samples[k][ser.key];
        if (yv < 0) yv = 0;
        if (yv > yMax) yv = yMax;
        var py = padT + plotH * (1 - yv / yMax);
        if (k === 0) ctx.moveTo(xv, py);
        else ctx.lineTo(xv, py);
      }
      ctx.stroke();

      if (ser.fill && n > 1) {
        ctx.lineTo(padL + ((startSlot + n - 1) / span) * plotW, padT + plotH);
        ctx.lineTo(padL + (startSlot / span) * plotW, padT + plotH);
        ctx.closePath();
        ctx.fillStyle = ser.fill;
        ctx.fill();
      }

      var lastX = padL + ((startSlot + n - 1) / span) * plotW;
      var lastV = samples[n - 1][ser.key];
      if (lastV < 0) lastV = 0;
      if (lastV > yMax) lastV = yMax;
      var lastY = padT + plotH * (1 - lastV / yMax);
      ctx.fillStyle = ser.color;
      ctx.beginPath();
      ctx.arc(lastX, lastY, 2.5, 0, Math.PI * 2);
      ctx.fill();
      ctx.restore();
    }

    ctx.fillStyle = "#7c7a70";
    ctx.textAlign = "left";
    ctx.textBaseline = "bottom";
    ctx.fillText("-" + String(MAX_GRAPH_SAMPLES), padL, cssH - 2);
    ctx.textAlign = "right";
    ctx.fillText("now", cssW - padR, cssH - 2);
    ctx.restore();
  }

  function drawTelemetryGraphs() {
    var samples = state.telemetryHistory;
    var pill = $("graph-sample-pill");
    if (pill) {
      pill.textContent = String(samples.length) + " / " + String(MAX_GRAPH_SAMPLES) + (state.graphsPaused ? " (paused)" : "");
    }

    if (isDetailsOpen("acc-diag") && isDetailsOpen("acc-graphs")) {
      renderSparkCanvas("canvas-fps", samples, [
        { key: "totalFps", color: "#58a96c", width: 1.8, dashed: true },
        { key: "realFps", color: "#e0a458", width: 2.1, fill: "rgba(217,115,50,0.12)" }
      ], { minMaxVal: 60, step: 30, decimals: 0, refs: [30, 60, 120] });

      renderSparkCanvas("canvas-ms", samples, [
        { key: "frameMs", color: "#d49b35", width: 2.0, fill: "rgba(212,155,53,0.10)" },
        { key: "upMs", color: "#9c9a90", width: 1.8 },
        { key: "fgMs", color: "#d15858", width: 1.8 }
      ], { minMaxVal: 20, step: 8, decimals: 1, refs: [16.67, 33.33] });
    }

    var fpsStatsEl = $("fps-graph-stats");
    if (fpsStatsEl) {
      var sr = seriesStats(samples, "realFps");
      var st = seriesStats(samples, "totalFps");
      fpsStatsEl.textContent = sr
        ? ("Real " + fmtNum(sr.min, 1) + "/" + fmtNum(sr.avg, 1) + "/" + fmtNum(sr.max, 1) +
          " \u00b7 Total " + fmtNum(st.min, 1) + "/" + fmtNum(st.avg, 1) + "/" + fmtNum(st.max, 1))
        : "Real: -- \u00b7 Total: --";
    }
    var msStatsEl = $("ms-graph-stats");
    if (msStatsEl) {
      var sf = seriesStats(samples, "frameMs");
      var su = seriesStats(samples, "upMs");
      var sg = seriesStats(samples, "fgMs");
      msStatsEl.textContent = sf
        ? ("Frame " + fmtNum(sf.avg, 1) + "/" + fmtNum(sf.max, 1) + " ms" +
          " \u00b7 Up " + fmtNum(su.avg, 2) + "/" + fmtNum(su.max, 2) + " ms" +
          " \u00b7 FG " + fmtNum(sg.avg, 2) + "/" + fmtNum(sg.max, 2) + " ms")
        : "Frame: -- \u00b7 Up: -- \u00b7 FG: --";
    }
  }

  function pushTelemetrySample(s) {
    if (state.graphsPaused || !s) return;
    var gpu = s.gpu || {};
    var realFps = (typeof gpu.real_fps === "number" && isFinite(gpu.real_fps)) ? gpu.real_fps : 0;
    var totalFps = (typeof gpu.total_fps === "number" && isFinite(gpu.total_fps) && gpu.total_fps > 0) ? gpu.total_fps : realFps;
    var frameMs = (typeof gpu.frame_time_ms === "number" && isFinite(gpu.frame_time_ms)) ? gpu.frame_time_ms : 0;
    var upMs = (typeof gpu.upscaler_gpu_ms === "number" && isFinite(gpu.upscaler_gpu_ms)) ? gpu.upscaler_gpu_ms : 0;
    var fgMs = (typeof gpu.fg_gpu_ms === "number" && isFinite(gpu.fg_gpu_ms)) ? gpu.fg_gpu_ms : 0;
    state.telemetryHistory.push({
      realFps: realFps,
      totalFps: totalFps,
      frameMs: frameMs,
      upMs: upMs,
      fgMs: fgMs
    });
    if (state.telemetryHistory.length > MAX_GRAPH_SAMPLES) {
      state.telemetryHistory.shift();
    }
    drawTelemetryGraphs();
  }

  /* ---------------- Browser BYO Pack Manager ---------------- */
  function fmtBytes(b) {
    if (typeof b !== "number" || !isFinite(b) || b <= 0) return "0 B";
    if (b >= 1024 * 1024) return (b / (1024 * 1024)).toFixed(2) + " MiB";
    if (b >= 1024) return (b / 1024).toFixed(1) + " KiB";
    return String(Math.round(b)) + " B";
  }

  function validatePackIdClient(id) {
    return /^[A-Za-z0-9][A-Za-z0-9_-]{0,47}$/.test(id);
  }

  function validatePackFileClient(name, size) {
    if (name === "manifest.ini") {
      if (size <= 0 || size > 256 * 1024) return "manifest.ini must be 1 B .. 256 KiB";
      return "";
    }
    if (name === "weights.bin") {
      if (size <= 0 || size > 32 * 1024 * 1024) return "weights.bin must be 1 B .. 32 MiB";
      return "";
    }
    if (name === "offsets.bin") {
      if (size !== 4768) return "offsets.bin must be exact 4768 B (d4r D4RK0002 header)";
      return "";
    }
    if (name === "lut.bin") {
      if (size !== 32768 && size !== 524288) return "lut.bin must be exact 32 KiB (1 table) or 512 KiB (16 tables)";
      return "";
    }
    if (/^[A-Za-z0-9][A-Za-z0-9_.-]{0,58}\.spv$/.test(name) && name.indexOf("..") === -1) {
      if (size < 20 || (size % 4) !== 0 || size > 2 * 1024 * 1024) {
        return name + " must be 20 B .. 2 MiB (4-byte aligned SPIR-V)";
      }
      return "";
    }
    return "Blocked file '" + name + "' (only manifest.ini, offsets.bin, weights.bin, lut.bin, or *.spv allowed)";
  }

  function isDlssPresetId(id) {
    var low = id ? String(id).trim().toLowerCase() : "";
    return low === "dlss_e" || low === "dlss_k";
  }

  function isFsr4SlotMode(mode) {
    var low = mode ? String(mode).trim().toLowerCase() : "";
    return low === "fsr4_full" || low === "fsr31_sharp";
  }

  function isFsr4i8Pack(pack) {
    return !!(pack && pack.manifest_valid &&
      String(pack.arch_tag || "").toLowerCase() === "fsr4_i8");
  }

  function isFsr4i8Detail(detail) {
    var d = detail ? String(detail) : "";
    return d.indexOf("FSR4-i8") !== -1 || d.indexOf("fsr4_i8") !== -1;
  }

  function findBackendPack(id) {
    var list = state.backends || [];
    var low = id ? String(id).toLowerCase() : "";
    for (var i = 0; i < list.length; i++) {
      if (list[i] && list[i].id && String(list[i].id).toLowerCase() === low) {
        return list[i];
      }
    }
    return null;
  }

  function renderBackendsList() {
    var box = $("ml-packs-list");
    if (!box) return;
    clearChildren(box);
    var list = state.backends || [];
    var curId = $("cfg-custom-backend") ? $("cfg-custom-backend").value.trim().toLowerCase() : "";

    if (!list.length) {
      var empty = document.createElement("div");
      empty.className = "dim small";
      empty.textContent = "No BYO packs installed yet.";
      box.appendChild(empty);
      return;
    }

    for (var i = 0; i < list.length; i++) {
      var p = list[i];
      var isSel = curId && p.id && String(p.id).toLowerCase() === curId;
      var row = document.createElement("div");
      row.className = "ml-pack-row" + (isSel ? " selected" : "");

      var main = document.createElement("div");
      main.className = "ml-pack-main";

      var head = document.createElement("div");
      head.className = "ml-pack-head";

      var title = document.createElement("strong");
      title.className = "mono small";
      title.textContent = p.id || "pack";
      head.appendChild(title);

      var vp = document.createElement("span");
      vp.className = "tag";
      vp.textContent = "v" + String(p.manifest_version || 1) + (p.arch_tag ? (" \u00b7 " + p.arch_tag) : "");
      head.appendChild(vp);

      var okp = document.createElement("span");
      okp.className = "tag " + (p.manifest_valid ? "tag-ok" : "tag-warn");
      okp.textContent = p.manifest_valid ? "Valid" : "Incomplete";
      if (p.manifest_error) okp.title = p.manifest_error;
      head.appendChild(okp);

      if (p.require_fp16) {
        var fp = document.createElement("span");
        fp.className = "tag tag-acc";
        fp.textContent = "FP16";
        head.appendChild(fp);
      }

      var sub = document.createElement("div");
      sub.className = "ml-pack-sub mono";
      var fileCount = (p.files && p.files.length) ? p.files.length : 0;
      var parts = [
        String(p.kernel_count || 0) + " kernels",
        String(p.step_count || 0) + " steps",
        fmtBytes(p.weight_bytes || 0) + " weights",
        String(fileCount) + (fileCount === 1 ? " file" : " files")
      ];
      if (!p.manifest_valid && p.manifest_error) {
        parts.push("[" + p.manifest_error + "]");
      }
      sub.textContent = parts.join(" \u00b7 ");

      main.appendChild(head);
      main.appendChild(sub);

      var acts = document.createElement("div");
      acts.className = "ml-pack-actions";

      var btnSel = document.createElement("button");
      btnSel.type = "button";
      btnSel.className = "btn " + (isSel ? "btn-primary" : "btn-ghost") + " btn-xs";
      btnSel.textContent = isSel ? "Selected" : "Select";
      btnSel.addEventListener("click", (function (packId) {
        return function () {
          var inp = $("cfg-custom-backend");
          if (inp) inp.value = packId;
          var upInp = $("ml-upload-id");
          if (upInp) upInp.value = packId;
          if (isDlssPresetId(packId)) {
            state.dlssPreset = String(packId).toLowerCase();
          } else if (isFsr4SlotMode(packId) && isFsr4SlotMode(state.uiUpscalerMode)) {
            var fslot = String(packId).toLowerCase();
            state.uiUpscalerMode = fslot;
            if (state.config) state.config.upscaler = fslot;
            setActiveButtons("upscaler-choices", "data-upscaler", fslot);
          } else if (state.uiUpscalerMode === "dlss") {
            state.uiUpscalerMode = "custom_ml";
            state.dlssManagerOpen = false;
            setActiveButtons("upscaler-choices", "data-upscaler", "custom_ml");
          }
          updateCustomMlPanel();
          updateDlssUi();
          renderBackendsList();
          setDirty(true);
          showToast("Selected pack '" + packId + "'");
        };
      })(p.id));
      acts.appendChild(btnSel);

      var btnDel = document.createElement("button");
      btnDel.type = "button";
      btnDel.className = "btn btn-danger btn-xs";
      btnDel.textContent = "Delete";
      btnDel.addEventListener("click", (function (packId) {
        return function () {
          if (window.confirm && !window.confirm("Delete BYO pack '" + packId + "' from PS5?")) return;
          deleteBackendPack(packId);
        };
      })(p.id));
      acts.appendChild(btnDel);

      row.appendChild(main);
      row.appendChild(acts);
      box.appendChild(row);
    }
  }

  function loadBackends() {
    apiFetch("/api/backends").then(function (data) {
      state.backends = (data && data.backends) ? data.backends : [];
      renderBackendsList();
      if (state.status) renderReadiness(state.status);
      else updateDlssUi();
    }).catch(function () {
      var box = $("ml-packs-list");
      if (box) {
        clearChildren(box);
        var errEl = document.createElement("div");
        errEl.className = "dim small";
        errEl.textContent = "Unable to list packs.";
        box.appendChild(errEl);
      }
      updateDlssUi();
    });
  }

  function deleteBackendPack(packId) {
    apiFetch("/api/backends/" + encodeURIComponent(packId), { method: "DELETE" }).then(function () {
      showToast("Deleted pack '" + packId + "'");
      loadBackends();
    }).catch(function (e) {
      showToast("Delete pack failed: " + e.message, "err");
    });
  }

  function uploadBackendFiles(fileList) {
    if (state.uploadingPack) {
      showToast("Upload already in progress", "warn");
      return;
    }
    var idInput = $("ml-upload-id");
    var cfgInput = $("cfg-custom-backend");
    var packId = (idInput && idInput.value.trim()) || (cfgInput && cfgInput.value.trim()) || "";
    if (!validatePackIdClient(packId)) {
      showToast("Enter a valid Pack ID (e.g. fsr4_full, dlss_e, dlss_k)", "err");
      if (idInput) idInput.focus();
      return;
    }
    if (!fileList || !fileList.length) return;

    var files = [];
    for (var i = 0; i < fileList.length; i++) {
      var f = fileList[i];
      var err = validatePackFileClient(f.name, f.size);
      if (err) {
        showToast(err, "err");
        return;
      }
      files.push(f);
    }

    files.sort(function (a, b) {
      var rank = function (n) {
        if (n === "manifest.ini") return 2;
        if (n === "offsets.bin") return 1;
        return 0;
      };
      return rank(a.name) - rank(b.name);
    });

    var stEl = $("ml-upload-status");
    state.uploadingPack = true;
    if (stEl) {
      stEl.className = "stat-strip mono mt-sm";
      stEl.textContent = "Uploading " + String(files.length) + " file(s) to " + packId + "...";
    }

    var idx = 0;
    var lastPack = null;
    function nextFile() {
      if (idx >= files.length) {
        state.uploadingPack = false;
        if (cfgInput && !cfgInput.value.trim()) {
          cfgInput.value = packId;
          updateCustomMlPanel();
          setDirty(true);
        }
        if (stEl) {
          var okPack = lastPack && lastPack.manifest_valid;
          stEl.className = "stat-strip mono mt-sm " + (okPack ? "ok" : "warn");
          stEl.textContent = okPack
            ? ("Uploaded " + packId + " (" + String(lastPack.step_count || 0) + " steps, " + fmtBytes(lastPack.weight_bytes || 0) + ") \u2014 click Apply.")
            : ("Uploaded " + String(files.length) + " file(s) to " + packId + (lastPack && lastPack.manifest_error ? (" \u2014 " + lastPack.manifest_error) : ""));
        }
        showToast("Uploaded " + String(files.length) + " file(s) to '" + packId + "'");
        loadBackends();
        return;
      }
      var f = files[idx];
      if (stEl) {
        stEl.textContent = "Uploading (" + String(idx + 1) + "/" + String(files.length) + "): " + f.name + " (" + fmtBytes(f.size) + ")...";
      }
      var url = "/api/backends/upload?id=" + encodeURIComponent(packId) + "&file=" + encodeURIComponent(f.name);
      fetch(url, {
        method: "POST",
        cache: "no-store",
        headers: { "Content-Type": "application/octet-stream" },
        body: f
      }).then(function (r) {
        return r.text().then(function (txt) {
          var data = null;
          try { data = JSON.parse(txt); } catch (e) { data = { ok: false, error: txt || ("HTTP " + r.status) }; }
          if (!r.ok) {
            throw new Error((data && data.error) ? data.error : ("HTTP " + r.status));
          }
          if (data && data.pack) lastPack = data.pack;
          idx++;
          nextFile();
        });
      }).catch(function (e) {
        state.uploadingPack = false;
        if (stEl) {
          stEl.className = "stat-strip mono mt-sm warn";
          stEl.textContent = "Upload failed on " + f.name + ": " + e.message;
        }
        showToast("Upload failed (" + f.name + "): " + e.message, "err");
        loadBackends();
      });
    }
    nextFile();
  }

  /* ---------------- Upscaler & BYO Sub-Panels ---------------- */
  function setTag(id, text, cls) {
    var el = $(id);
    if (!el) return;
    el.textContent = text;
    el.className = "tag" + (cls ? " " + cls : "");
  }

  function setChoiceDisabled(containerId, attr, val, disabled) {
    var box = $(containerId);
    if (!box) return;
    var btn = box.querySelector("[" + attr + '="' + val + '"]');
    if (btn) btn.disabled = !!disabled;
  }

  function setChoiceSub(tagId, text, kind) {
    var el = $(tagId);
    if (!el) return;
    el.textContent = text;
    el.className = "choice-sub" + (kind ? " " + kind : "");
  }

  function updateDlssUi() {
    var packE = findBackendPack("dlss_e");
    var packK = findBackendPack("dlss_k");
    var readyE = !!(packE && packE.manifest_valid);
    var readyK = !!(packK && packK.manifest_valid);
    var curPreset = (state.dlssPreset === "dlss_k") ? "dlss_k" : "dlss_e";
    var curPack = (curPreset === "dlss_k") ? packK : packE;
    var curReady = (curPreset === "dlss_k") ? readyK : readyE;

    if (readyE && readyK) {
      setChoiceSub("tag-up-dlss", "Ready (E+K)", "ok");
      setTag("dlss-pack-pill", "Ready: E + K", "tag-ok");
    } else if (readyE) {
      setChoiceSub("tag-up-dlss", "Ready (E)", "ok");
      setTag("dlss-pack-pill", "Ready: E", "tag-ok");
    } else if (readyK) {
      setChoiceSub("tag-up-dlss", "Ready (K)", "ok");
      setTag("dlss-pack-pill", "Ready: K", "tag-ok");
    } else {
      setChoiceSub("tag-up-dlss", "BYO weights", "warn");
      setTag("dlss-pack-pill", "BYO weights", "tag-warn");
    }

    setChoiceSub("tag-dlss-e", readyE ? "Ready" : (packE ? "Incomplete" : "BYO weights"), readyE ? "ok" : "warn");
    setChoiceSub("tag-dlss-k", readyK ? "Ready" : (packK ? "Incomplete" : "BYO weights"), readyK ? "ok" : "warn");
    setActiveButtons("dlss-preset-choices", "data-dlss-preset", curPreset);

    var isDlss = (state.uiUpscalerMode === "dlss");
    var isCustom = (state.uiUpscalerMode === "custom_ml");
    var isFsr4 = isFsr4SlotMode(state.uiUpscalerMode);
    if ($("dlss-preset-wrap")) $("dlss-preset-wrap").classList.toggle("hidden", !isDlss);
    if ($("custom-backend-wrap")) {
      $("custom-backend-wrap").classList.toggle("hidden", !(isCustom || ((isDlss || isFsr4) && state.dlssManagerOpen)));
    }

    var warnEl = $("dlss-base-warn");
    if (warnEl) {
      var st = state.status || {};
      var isPro = (st.console_model_id === 2);
      warnEl.classList.toggle("hidden", !(curPreset === "dlss_k" && !isPro));
    }

    var ctaEl = $("dlss-byo-cta");
    if (ctaEl) {
      ctaEl.classList.toggle("hidden", curReady);
      if ($("dlss-missing-id")) $("dlss-missing-id").textContent = curPreset;
      if ($("dlss-pack-cmd")) {
        $("dlss-pack-cmd").textContent = (curPreset === "dlss_k")
          ? "python3 scripts/pack_dlss_byo.py --preset k --d4r-model <k-model-dir> --out ./dlss_k"
          : "python3 scripts/pack_dlss_byo.py --preset e --safetensors <model.safetensors> --out ./dlss_e";
      }
      if ($("dlss-d4r-dropin-note")) {
        $("dlss-d4r-dropin-note").classList.toggle("hidden", curPreset !== "dlss_k");
      }
    }

    var strip = $("dlss-status-strip");
    if (strip) {
      var s = state.status || {};
      var activeCfgId = (state.config && state.config.custom_backend_id) ? String(state.config.custom_backend_id).toLowerCase() : "";
      var mlDet = s.custom_ml_detail ? String(s.custom_ml_detail) : "";
      if (s.custom_ml_loaded && s.upscaler_id === "custom_ml" && activeCfgId === curPreset) {
        strip.className = "stat-strip mono byo-strip ok";
        strip.textContent = "Active " + curPreset + ": " + String(s.custom_ml_steps || 0) + " steps \u00b7 " +
          String(s.custom_ml_vram_mib || 0) + " MiB \u00b7 " +
          (mlDet ? mlDet : (s.custom_ml_fp16_active ? "FP16" : "FP32"));
      } else if (!s.custom_ml_loaded && s.upscaler_id === "custom_ml" && activeCfgId === curPreset && mlDet) {
        strip.className = "stat-strip mono byo-strip warn";
        strip.textContent = "DLSS (" + curPreset + "): " + mlDet;
      } else if (curReady && curPack) {
        var archTag = curPack.arch_tag ? (" [" + curPack.arch_tag + "]") : "";
        strip.className = "stat-strip mono byo-strip ok";
        strip.textContent = "Installed " + curPreset + archTag + ": " + String(curPack.step_count || 0) + " steps \u00b7 " +
          fmtBytes(curPack.weight_bytes || 0);
      } else if (curPack) {
        var errTxt = curPack.manifest_error ? (" (" + curPack.manifest_error + ")") : "";
        strip.className = "stat-strip mono byo-strip warn";
        strip.textContent = "DLSS (" + curPreset + "): incomplete" + errTxt;
      } else {
        strip.className = "stat-strip mono byo-strip";
        strip.textContent = (curPreset === "dlss_k")
          ? "Upload d4r offsets.bin + weights.bin + lut.bin or packed weights.bin"
          : "Upload manifest.ini + weights.bin for " + curPreset;
      }
    }
    updateFsr4Ui();
    updateQualityVisibility();
    updateSectionSummaries();
  }

  function updateFsr4Ui() {
    var wrap = $("fsr4-byo-wrap");
    var isFsr4 = isFsr4SlotMode(state.uiUpscalerMode);
    var curSlot = isFsr4 ? String(state.uiUpscalerMode).toLowerCase() : "fsr4_full";
    var curPack = findBackendPack(curSlot);
    var curReady = !!(curPack && curPack.manifest_valid);
    var curIsI8 = isFsr4i8Pack(curPack);
    $("int8-post-row").classList.toggle("hidden", !isFsr4 || !curIsI8);
    $("recon-row").classList.toggle("hidden", !state.configTitleId || curSlot !== "fsr4_full" || !curIsI8);

    if (wrap) wrap.classList.toggle("hidden", !isFsr4);
    if (!isFsr4) return;

    var s = state.status || {};
    var mlDet = s.custom_ml_detail ? String(s.custom_ml_detail) : "";
    var activeHere = !!(s.custom_ml_loaded && s.upscaler_id === curSlot);

    if (activeHere && isFsr4i8Detail(mlDet)) {
      setTag("fsr4-pack-pill", mlDet.indexOf("1800p") >= 0 ? "Active: FSR 4 INT8 1800p to 2160p" : "Active: FSR 4 INT8", "tag-ok");
    } else if (activeHere) {
      setTag("fsr4-pack-pill", "Active: BYO ML", "tag-ok");
    } else if (curIsI8) {
      setTag("fsr4-pack-pill", "Ready: FSR 4 INT8", "tag-ok");
    } else if (curReady) {
      setTag("fsr4-pack-pill", "Ready: BYO ML", "tag-ok");
    } else if (curPack) {
      setTag("fsr4-pack-pill", "BYO Incomplete", "tag-warn");
    } else {
      setTag("fsr4-pack-pill", "Built-in fallback", "");
    }

    var ctaEl = $("fsr4-byo-cta");
    if (ctaEl) {
      ctaEl.classList.toggle("hidden", curReady);
      if ($("fsr4-pack-cmd")) {
        $("fsr4-pack-cmd").textContent =
          "python3 scripts/pack_fsr4_byo.py --fsr4-dir <fsr4_model_v07_i8_quality> --out ./" + curSlot;
      }
    }

    var strip = $("fsr4-status-strip");
    if (strip) {
      if (activeHere) {
        strip.className = "stat-strip mono byo-strip ok";
        strip.textContent = "Active " + curSlot + ": " + String(s.custom_ml_steps || 0) + " passes \u00b7 " +
          String(s.custom_ml_vram_mib || 0) + " MiB \u00b7 " +
          (mlDet ? mlDet : (s.custom_ml_fp16_active ? "FP16-PkFMA" : "FP32"));
      } else if (!s.custom_ml_loaded && s.upscaler_id === curSlot && mlDet) {
        strip.className = "stat-strip mono byo-strip warn";
        strip.textContent = "FSR 4 BYO (" + curSlot + "): " + mlDet;
      } else if (curReady && curPack) {
        var archTag = curPack.arch_tag ? (" [" + curPack.arch_tag + "]") : "";
        strip.className = "stat-strip mono byo-strip ok";
        strip.textContent = "Installed " + curSlot + archTag + ": " + String(curPack.step_count || 0) + " passes \u00b7 " +
          fmtBytes(curPack.weight_bytes || 0);
      } else if (curPack) {
        var errTxt = curPack.manifest_error ? (" (" + curPack.manifest_error + ")") : "";
        strip.className = "stat-strip mono byo-strip warn";
        strip.textContent = "FSR 4 BYO (" + curSlot + "): incomplete" + errTxt;
      } else {
        strip.className = "stat-strip mono byo-strip";
        strip.textContent = "Built-in FSR 4 Ultra active (optional 129 KiB FSR 4 INT8 weights.bin)";
      }
    }
  }

  function jumpToByoPackManager(packId) {
    state.dlssManagerOpen = true;
    var upInp = $("ml-upload-id");
    if (upInp && packId) upInp.value = packId;
    updateDlssUi();
    loadBackends();
    var target = $("byo-packs") || $("custom-backend-wrap");
    if (target && target.scrollIntoView) {
      target.scrollIntoView({ behavior: "smooth", block: "nearest" });
    }
    if (upInp) upInp.focus();
  }

  function updateCustomMlPanel() {
    var input = $("cfg-custom-backend");
    var idVal = input ? input.value.trim() : "";
    var low = idVal.toLowerCase();
    var chips = $("ml-preset-chips");
    if (chips) {
      var btns = chips.querySelectorAll("[data-ml-id]");
      for (var i = 0; i < btns.length; i++) {
        var cid = btns[i].getAttribute("data-ml-id");
        var isMatch = cid ? (low === cid) : (low !== "fsr4_full" && low !== "dlss_e" && low !== "dlss_k");
        btns[i].classList.toggle("active", isMatch);
      }
    }
    var warnEl = $("custom-ml-base-warn");
    if (warnEl) {
      var s = state.status || {};
      var isPro = (s.console_model_id === 2);
      var isDlssK = (low === "dlss_k" || low.indexOf("dlss_k") === 0);
      warnEl.classList.toggle("hidden", !(isDlssK && !isPro));
    }
  }

  function qualityPercent(preset) {
    var ratios = { native_aa: 1, ultra_quality: 1.3, quality: 1.5, balanced: 1.7,
      performance: 2, ultra_perf: 3 };
    return ratios[preset] ? Math.round(100 / ratios[preset]) : 0;
  }

  function updateQualityVisibility() {
    var wrap = $("quality-wrap");
    if (!wrap) return;
    var s = state.status || {};
    var drs = s.drs || {};
    var idle = s.lifecycle_state === "idle" || (!s.title_id && !s.target_pid);
    var off = state.uiUpscalerMode === "off";
    var ready = !!(s.auto_diag || state.autoDiagLoaded);
    var available = !idle && !off && (drs.active || (drs.supported && ready && !hasZeroLiveCvars(s)));
    var buttons = wrap.querySelectorAll("[data-quality]");
    for (var i = 0; i < buttons.length; ++i) buttons[i].disabled = !available;
    var active = idle ? "No game" : (s.active_upscaler_name || s.upscaler_id || "Unknown");
    var dims = !idle && s.render_width && s.render_height && s.output_width && s.output_height
      ? " | " + s.render_width + "x" + s.render_height + " to " + s.output_width + "x" + s.output_height : "";
    $("quality-live").textContent = "Selected: " + upscalerLabelFromUi() + " | Active: " + active + dims;
    $("quality-help").textContent = idle ? "Start a game to check resolution controls." :
      off ? "Select an upscaler to use quality presets." :
      !available && drs.supported && !ready ? "Checking game resolution controls..." :
      !available ? "Game resolution control unavailable. FSR can still use the game's own render resolution." :
      "Enable DRS Override and apply to set the game's render scale. Custom DRS uses Min and Max.";
  }

  function hasZeroLiveCvars(s) {
    var ad = (s && s.auto_diag) ? s.auto_diag : state.autoDiag;
    if (!ad || !ad.adapter_trace || !ad.adapter_trace.length) return false;
    var sawZero = false;
    var sawNonZero = false;
    for (var i = 0; i < ad.adapter_trace.length; i++) {
      var tr = ad.adapter_trace[i];
      var reason = (tr && tr.reason) ? String(tr.reason) : "";
      if (/live_cvars=0(?:\b|[^0-9])/.test(reason)) sawZero = true;
      else if (/live_cvars=[1-9]/.test(reason)) sawNonZero = true;
    }
    return sawZero && !sawNonZero;
  }

  function updateDrsVisibility() {
    var acc = $("acc-drs");
    if (!acc) return;
    var s = state.status || {};
    var c = state.config || {};
    var drs = s.drs || {};
    var diagReady = !!(s.auto_diag || state.autoDiagLoaded);
    var hasLiveDrs = !!(
      c.drs_override_enabled ||
      drs.active ||
      (drs.supported && diagReady && !hasZeroLiveCvars(s))
    );
    acc.classList.toggle("hidden", !hasLiveDrs);
    updateQualityVisibility();
  }

  function loadAutoDiag(key, force) {
    if (!force && state.autoDiagInFlightKey === key) return;
    state.autoDiagInFlightKey = key;
    apiFetch("/api/report").then(function (data) {
      if (state.autoDiagInFlightKey !== key) return;
      state.autoDiagInFlightKey = "";
      state.autoDiagKey = key;
      state.autoDiag = (data && data.auto_diag) ? data.auto_diag : null;
      state.autoDiagLoaded = true;
      updateDrsVisibility();
    }).catch(function () {
      if (state.autoDiagInFlightKey !== key) return;
      state.autoDiagInFlightKey = "";
      state.autoDiagKey = key;
      state.autoDiag = null;
      state.autoDiagLoaded = true;
      updateDrsVisibility();
    });
  }

  function isMotionAllowed() {
    var s = state.status || {};
    return !!s.motion_ok;
  }

  function updateFgMotionVisibility() {
    var s = state.status || {};
    var c = state.config || {};
    var injected = !!s.module_injected;
    var showMotion = isMotionAllowed();
    var fgGrid = $("fg-choices");
    if (fgGrid) {
      fgGrid.className = "choice-grid choice-2";
      var btn = fgGrid.querySelector('[data-fg="motion"]');
      if (btn) {
        btn.hidden = !showMotion;
        btn.classList.toggle("hidden", !showMotion);
        btn.disabled = !showMotion || !(s.crimson && s.crimson.gate) || (injected && !s.fg_ready);
        btn.title = showMotion ? "" : "Requires verified native game profile";
      }
    }
    var effMode = (!showMotion && c.fg_mode === "motion" && c.fg_mode !== "lsfg4") ? "fsr3_fg" : (c.fg_mode || "off");
    setActiveButtons("fg-choices", "data-fg", effMode);
    $("fg-lag-row").classList.toggle("hidden", effMode === "off");
    $("fg-hud-row").classList.add("hidden");   /* cada gerador ja cuida dos textos sozinho */
    var lsfgHudUnsupported = (effMode === "lsfg4");
    if ($("cfg-hud")) $("cfg-hud").disabled = lsfgHudUnsupported;
    $("fg-hud-row").classList.toggle("disabled", lsfgHudUnsupported);
    if ($("cfg-hud-note")) {
      $("cfg-hud-note").textContent = lsfgHudUnsupported
        ? "not supported for LSFG 4 \u00b7 saved for other generators"
        : "keep static details stable";
    }
    if ($("fg-lsfg-hud-note")) $("fg-lsfg-hud-note").classList.add("hidden");
    var gta = effMode !== "off" && s.title_id === "PPSA38500" &&
      (s.console_model_id === 1 || s.console_model_id === 2);
    $("fg-edge-row").classList.toggle("hidden", effMode !== "fsr3_fg");
    $("fg-adaptive-row").classList.toggle("hidden", c.fg_mode !== "fsr3_fg" || !s.title_id || (!c.adaptive_fg && !(s.display_refresh_hz > 60)));
    $("fg-lag-test-row").classList.toggle("hidden", effMode !== "fsr3_fg" || !s.title_id);
    $("gta-hud-row").classList.toggle("hidden", !gta || !$("cfg-hud").checked || lsfgHudUnsupported);
    if ($("btn-mult-x3")) $("btn-mult-x3").disabled = (effMode === "motion");
  }

  function renderReadiness(s) {
    if (!s) return;
    var linked = !!s.ps5vk_linked;
    var injected = !!s.module_injected;
    var isBasePs5 = (s.console_model_id === 1);
    var mlDet = s.custom_ml_detail ? String(s.custom_ml_detail) : "";
    var isI8Active = !!(s.custom_ml_loaded && isFsr4i8Detail(mlDet));
    var hasI8Sharp = isFsr4i8Pack(findBackendPack("fsr31_sharp"));
    var hasI8Full = isFsr4i8Pack(findBackendPack("fsr4_full"));

    setChoiceDisabled("upscaler-choices", "data-upscaler", "fsr31", injected && !s.fsr3_ready);
    setChoiceDisabled("upscaler-choices", "data-upscaler", "fsr31_sharp", injected && !s.fsr31_sharp_ready);
    setChoiceDisabled("upscaler-choices", "data-upscaler", "fsr4_full", injected && !s.fsr4_full_ready);
    setChoiceDisabled("upscaler-choices", "data-upscaler", "pssr", isBasePs5);

    if ($("lbl-up-fsr31_sharp")) {
      $("lbl-up-fsr31_sharp").textContent = (hasI8Sharp || (s.upscaler_id === "fsr31_sharp" && isI8Active))
        ? "FSR 4 INT8"
        : "FSR 3.1.6 Sharp";
    }
    if ($("sub-up-fsr31_sharp")) {
      $("sub-up-fsr31_sharp").textContent = (s.upscaler_id === "fsr31_sharp" && isI8Active)
        ? "BYO active"
        : (hasI8Sharp ? "BYO ready" : "High detail");
    }
    if ($("lbl-up-fsr4_full")) {
      $("lbl-up-fsr4_full").textContent = (hasI8Full || (s.upscaler_id === "fsr4_full" && isI8Active))
        ? "FSR 4 INT8"
        : "FSR 4";
    }
    if ($("sub-up-fsr4_full")) {
      $("sub-up-fsr4_full").textContent = (s.upscaler_id === "fsr4_full" && isI8Active)
        ? "INT8 active"
        : (hasI8Full ? "INT8 ready" : "Ultra \u00b7 BYO INT8");
    }
    if ($("tag-up-pssr")) {
      $("tag-up-pssr").textContent = isBasePs5 ? "PS5 Pro only" : "PS5 Pro native";
    }
    if ($("tag-up-custom_ml")) {
      $("tag-up-custom_ml").textContent = s.custom_ml_loaded
        ? ("Loaded (" + String(s.custom_ml_steps || 0) + " st)")
        : "BYO pack";
    }

    if ($("ml-fp16-pill")) {
      if (s.custom_ml_fp16_active) setTag("ml-fp16-pill", "FP16 Active", "tag-ok");
      else if (linked) setTag("ml-fp16-pill", "FP32", "");
      else setTag("ml-fp16-pill", "FP16: --", "");
    }
    var mlStrip = $("custom-ml-status-strip");
    if (mlStrip) {
      if (s.custom_ml_loaded) {
        mlStrip.className = "stat-strip mono mt-sm ok";
        mlStrip.textContent = "Loaded: " + String(s.custom_ml_steps || 0) + " steps \u00b7 " +
          String(s.custom_ml_vram_mib || 0) + " MiB \u00b7 " +
          (s.custom_ml_fp16_active ? "FP16" : "FP32") +
          (mlDet ? (" \u00b7 " + mlDet) : "");
      } else if (mlDet) {
        mlStrip.className = "stat-strip mono mt-sm warn";
        mlStrip.textContent = "BYO Pack: " + mlDet;
      } else {
        mlStrip.className = "stat-strip mono mt-sm";
        mlStrip.textContent = "BYO Pack: Standby";
      }
    }

    var locked = !(s.crimson && s.crimson.gate);
    setChoiceDisabled("fg-choices", "data-fg", "fsr3_fg", locked || (injected && !s.fg_ready));
    setChoiceDisabled("fg-choices", "data-fg", "lsfg4", locked || !packFits(s));
    updateFgMotionVisibility();
    updateDlssUi();
  }

  /* ---------------- Accordion Right-Side Live Summaries ---------------- */
  function upscalerLabelFromUi() {
    var m = state.uiUpscalerMode;
    var s = state.status || {};
    var mlDet = s.custom_ml_detail ? String(s.custom_ml_detail) : "";
    var isI8 = !!(s.custom_ml_loaded && isFsr4i8Detail(mlDet));
    if (m === "off") return "OFF";
    if (m === "fsr31") return "FSR 3.1.6";
    if (m === "fsr31_sharp") return (isI8 && s.upscaler_id === "fsr31_sharp") ? "FSR 4 INT8 (BYO)" : "FSR 3.1.6 Sharp";
    if (m === "fsr4_full") return (isI8 && s.upscaler_id === "fsr4_full") ? "FSR 4 INT8 (BYO)" : "FSR 4";
    if (m === "pssr") return "PSSR";
    if (m === "dlss") return (state.dlssPreset === "dlss_k") ? "DLSS (BYO \u00b7 K)" : "DLSS (BYO \u00b7 E)";
    if (m === "custom_ml") {
      var cid = $("cfg-custom-backend") ? $("cfg-custom-backend").value.trim() : "";
      return cid ? ("Custom ML (" + cid + ")") : "Custom ML";
    }
    return "OFF";
  }

  function updateSectionSummaries() {
    var c = state.config || {};
    var s = state.status || {};
    var qmap = {
      native_aa: "Native AA", ultra_quality: "Ultra Q", quality: "Quality",
      balanced: "Balanced", performance: "Perf", ultra_perf: "Ultra Perf", custom_drs: "Custom DRS"
    };
    var qLabel = qmap[c.quality_preset || "quality"] || "Quality";
    if ($("val-quality-cur")) $("val-quality-cur").textContent = qLabel;

    var sumUp = $("sum-upscaler");
    if (sumUp) {
      var upParts = [upscalerLabelFromUi()];
      if (state.uiUpscalerMode !== "off" && s.drs && s.drs.active &&
          state.drsFixedMode && Number($("cfg-render-scale").value) === qualityPercent(c.quality_preset)) {
        upParts.push(qLabel);
      }
      if ($("cfg-rcas-enabled") && $("cfg-rcas-enabled").checked && $("cfg-rcas-sharp")) {
        upParts.push("RCAS " + Number($("cfg-rcas-sharp").value).toFixed(2));
      }
      if ($("cfg-split-compare")) {
        var sp = parseInt($("cfg-split-compare").value, 10) || 0;
        if (sp > 0) upParts.push("Split " + String(sp) + "%");
      }
      sumUp.textContent = upParts.join(" \u00b7 ");
    }

    var sumFg = $("sum-fg");
    if (sumFg) {
      var showMotion = isMotionAllowed();
      var fgm = (!showMotion && c.fg_mode === "motion") ? "fsr3_fg" : (c.fg_mode || "off");
      if (fgm === "off") {
        sumFg.textContent = "OFF";
      } else {
        var fgName = (fgm === "motion" ? "MOTION" : (fgm === "lsfg4" ? "LSFG 4" : "FSR 3.1 FG"));
        var fgTxt = fgName + " \u00b7 " + String(c.fg_multiplier || 2) + "x";
        if (fgm === "fsr3_fg" && c.adaptive_fg && c.fg_mode === "fsr3_fg") {
          var live = s.title_id && s.title_id === state.configTitleId && s.fg_mode_id === "fsr3_fg" &&
            s.fg_buffers_registered && s.gpu && s.gpu.generated_fps > 0;
          fgTxt = "FSR 3.1 FG \u00b7 Adaptive " + (live ? s.fg_multiplier + "x" : "waiting");
        }
        if (s.of_fg_active) fgTxt += " \u00b7 Optical Flow";
        sumFg.textContent = fgTxt;
      }
    }

    var sumDrs = $("sum-drs");
    if (sumDrs) {
      var drsOn = $("cfg-drs-override") ? $("cfg-drs-override").checked : !!c.drs_override_enabled;
      var drsS = s.drs || {};
      if (drsOn) {
        sumDrs.textContent = state.drsFixedMode && $("cfg-render-scale")
          ? ("On \u00b7 " + String(Number($("cfg-render-scale").value)) + "%")
          : ("On \u00b7 " + String($("cfg-drs-min") ? Number($("cfg-drs-min").value) : 50) + "%-" +
             String($("cfg-drs-max") ? Number($("cfg-drs-max").value) : 75) + "%");
      } else if (drsS.active && drsS.current_screen_pct) {
        sumDrs.textContent = "Live " + fmtNum(drsS.current_screen_pct, 0) + "%";
      } else {
        sumDrs.textContent = "Off";
      }
    }

    var sumAdv = $("sum-adv");
    if (sumAdv) {
      var skipOn = $("cfg-skip-orig") ? $("cfg-skip-orig").checked : !!c.skip_original_upscaler;
      var mvx = $("cfg-mv-x") ? Number($("cfg-mv-x").value) : 1.0;
      var mvy = $("cfg-mv-y") ? Number($("cfg-mv-y").value) : 1.0;
      var expm = $("cfg-exposure-mode") ? $("cfg-exposure-mode").value : "auto_smooth";
      sumAdv.textContent = (skipOn ? "Skip Native \u00b7 " : "") + "MV " + fmtNum(mvx, 1) + "/" + fmtNum(mvy, 1) + " \u00b7 " + expm;
    }
  }

  /* ---------------- Status HUD ---------------- */
  var pm = { key: "", previous: -1, bad: 0, good: 0, warning: "" };
  function renderPerformance(s, gpu, key, inactive) {
    var enabled = $("pm-enable");
    if (pm.key !== key) {
      enabled.checked = false;
      pm = { key: key, previous: -1, bad: 0, good: 0, warning: "" };
    }
    enabled.disabled = inactive;
    $("pm-controls").classList.toggle("hidden", !enabled.checked);
    var target = Number($("pm-target").value), budget = Number($("pm-budget").value);
    var valid = target >= 15 && target <= 120 && budget >= 0 && budget <= 100;
    var fresh = !inactive && pm.previous >= 0 && gpu.frames_processed > pm.previous;
    pm.previous = inactive ? -1 : gpu.frames_processed;
    function timed(v) { return v > 0 ? fmtNum(v, 2) + " ms" : "n/a"; }
    var n = fresh ? gpu.frame_intervals : 0;
    $("pm-summary").textContent = enabled.checked && valid ? target + " real FPS target" : "Manual";
    $("pm-active").textContent = inactive ? "Waiting for gameplay" :
      (s.upscaler || "OFF") + " / " + (s.fg_mode || "OFF") +
      (s.fg_mode_id && s.fg_mode_id !== "off" ? " " + s.fg_multiplier + "x" : "") +
      " | " + (s.render_width || "?") + "x" + (s.render_height || "?") + " to " +
      (s.output_width || "?") + "x" + (s.output_height || "?") +
      " | DMEM free " + (s.dmem && s.dmem.free_known ? fmtNum(s.dmem.free_mib, 0) + " MiB" : "unknown");
    $("pm-intervals").textContent = n ?
      "p50 " + timed(gpu.frame_p50_ms) + " | p95 " + timed(gpu.frame_p95_ms) +
      " | p99 " + timed(gpu.frame_p99_ms) + " | 1% low ~" + fmtNum(gpu.low_1pct_fps, 1) +
      " FPS | over 33.33 ms " + gpu.frames_over_33ms + "/" + n : "No fresh frame distribution";
    $("pm-gpu").textContent = fresh ?
      "Game scaler " + timed(gpu.original_upscaler_gpu_ms) + " | Up " + timed(gpu.upscaler_gpu_ms) +
      " | RCAS " + timed(gpu.rcas_gpu_ms) + " | FG " + timed(gpu.fg_gpu_ms) : "GPU timing unavailable";
    $("pm-events").textContent = inactive ? "" :
      "Worker queue " + (gpu.fg_queue_depth == null ? "?" : gpu.fg_queue_depth) +
      " | FG presented " + (s.fg_flips_presented || 0) + " | Cuts " + (gpu.frames_fg_skipped_cut || 0) +
      " | Ring misses " + (gpu.frames_missed_ring || 0) + " | Original kept " + (gpu.frames_refused_pm4 || 0);
    var signature = [enabled.checked, target, budget, s.config_generation, s.fg_mode, s.fg_multiplier,
      s.upscaler, gpu.history_resets, gpu.frames_fg_skipped_cut].join("/");
    if (pm.signature !== signature || !fresh || !valid || !enabled.checked || !(n >= 20)) {
      pm.signature = signature;
      pm.bad = pm.good = 0;
      pm.warning = "";
    } else {
      var slow = gpu.frame_p50_ms > 1000 / target + 0.1;
      var over = budget > 0 && gpu.upscaler_gpu_ms > budget && s.pm4_blocks_inserted > pm.inserted;
      var reason = over ? "Upscaler exceeds GPU budget" : slow ? "Real frame time above target" : "";
      pm.bad = reason ? (reason === pm.reason ? pm.bad + 1 : 1) : 0;
      pm.good = reason ? 0 : pm.good + 1;
      pm.reason = reason;
      if (pm.bad >= 3) pm.warning = reason;
      if (pm.good >= 6) pm.warning = "";
    }
    pm.inserted = s.pm4_blocks_inserted;
    $("pm-alert").textContent = !enabled.checked || inactive ? "" :
      !valid ? "Use 15-120 FPS and 0-100 ms." :
      s.oom_fallback_triggered || s.fg_oom_disabled ? "Memory fallback active" :
      !fresh || !(n >= 20) ? "Waiting for fresh frame samples" :
      pm.warning || (s.fg_mode_id !== "off" && s.fg_mode_id && !gpu.generated_fps ?
        "No generated frames measured" : "Monitoring");
  }

  function renderStatus(s) {
    if (!s) return;
    state.status = s;
    renderPowerOff(s);

    var conn = $("conn-pill");
    if (conn) {
      conn.textContent = "Connected :" + (s.http_port || 8568);
      conn.className = "conn ok";
    }
    if ($("hdr-meta")) {
      $("hdr-meta").textContent = "v" + (s.version || "0.2.0-alpha") + " \u00b7 " + (s.uptime_sec || 0) + "s";
    }

    var isIdle = (s.lifecycle_state === "idle" || (!s.title_id && !s.target_pid));
    var isPaused = (!isIdle && s.lifecycle_state === "paused_rest");
    var curTitle = isIdle ? "" : String(s.title_id || "");
    var ctxKey = isIdle ? "idle" : (curTitle + "|" + String(s.target_pid || 0));
    var cfgGen = (typeof s.config_generation === "number" && isFinite(s.config_generation)) ? s.config_generation : null;
    var reconnected = !!state.wasOffline;
    state.wasOffline = false;

    state.lastTitleId = curTitle;
    if ($("hud-game")) {
      $("hud-game").textContent = isIdle
        ? "Idle"
        : (s.game_name ? s.game_name : (s.title_id ? s.title_id : "Idle"));
    }
    if ($("hud-game-sub")) {
      if (isIdle) {
        $("hud-game-sub").textContent = "Waiting for game";
      } else if (isPaused) {
        var pSub = [];
        if (s.title_id) pSub.push(String(s.title_id));
        pSub.push("Paused");
        $("hud-game-sub").textContent = pSub.join(" \u00b7 ");
      } else {
        var detEng = s.detected_engine ? String(s.detected_engine) : "";
        var detUp = s.detected_upscaler ? String(s.detected_upscaler) : "";
        var engBits = detEng;
        if (detUp && detUp !== "Unknown") {
          engBits = engBits ? (engBits + " (" + detUp + ")") : detUp;
        }
        var gSub = [];
        if (s.title_id) gSub.push(String(s.title_id));
        if (engBits) gSub.push(engBits);
        else if (s.lifecycle_state && s.lifecycle_state !== "idle") gSub.push(String(s.lifecycle_state));
        $("hud-game-sub").textContent = gSub.length ? gSub.join(" \u00b7 ") : "Waiting for game";
      }
    }

    var gpu = s.gpu || {};
    var noModule = !isIdle && !s.module_injected && (s.inject_error || 0) !== 0;
    renderPerformance(s, gpu, ctxKey, isIdle || isPaused || noModule);
    var realFps = gpu.real_fps || 0;
    var genFps = gpu.generated_fps || 0;
    var totFps = (gpu.total_fps && gpu.total_fps > 0) ? gpu.total_fps : realFps;
    if ($("hud-fps")) {
      $("hud-fps").textContent = isIdle
        ? "0.0 FPS"
        : (fmtNum(genFps > 0.1 ? totFps : realFps, 1) + " FPS");
    }
    if ($("hud-fps-sub")) {
      $("hud-fps-sub").textContent = isIdle
        ? "No game running"
        : (genFps > 0.1
          ? ("Real " + fmtNum(realFps, 1) + " \u00b7 Gen " + fmtNum(genFps, 1))
          : (gpu.frame_time_ms > 0.05 ? (fmtNum(gpu.frame_time_ms, 1) + " ms frame") : "Native pacing"));
    }

    if ($("hud-gpu")) {
      $("hud-gpu").textContent = isIdle
        ? "Up 0.00 ms \u00b7 FG 0.00 ms"
        : ("Up " + fmtNum(gpu.upscaler_gpu_ms || 0, 2) + " ms \u00b7 FG " + fmtNum(gpu.fg_gpu_ms || 0, 2) + " ms");
    }
    if (noModule) {
      $("hud-fps").textContent = "FPS unavailable";
      $("hud-fps-sub").textContent = "Game detected / module inactive";
      $("hud-gpu").textContent = "Timing unavailable";
      $("pm-active").textContent = "Module inactive. Selected settings are not running.";
    }
    if ($("hud-perf")) {
      var resStr = "";
      if (isIdle) {
        resStr = "-- \u2192 --";
      } else if (s.render_width && s.output_width) {
        resStr = s.render_width + "x" + s.render_height + " \u2192 " + s.output_width + "x" + s.output_height;
      } else if (s.of_fg_active && s.fg_scanout_width && s.fg_scanout_height) {
        resStr = "Optical Flow \u00b7 " + String(s.fg_scanout_width) + "x" + String(s.fg_scanout_height);
      } else if (s.of_fg_active) {
        resStr = "Optical Flow";
      } else {
        resStr = "-- \u2192 --";
      }
      $("hud-perf").textContent = resStr;
    }

    var dmem = s.dmem || {};
    var totM = dmem.total_mib || 0;
    var resM = dmem.reserved_mib || 0;
    var freeM = dmem.free_mib || 0;
    var freeKnown = (dmem.free_known !== false);
    var bar = $("hud-dmem-bar");
    if ($("hud-dmem")) {
      $("hud-dmem").textContent = (!freeKnown)
        ? (totM > 0 ? (Math.round(totM) + " MiB total") : "N/A")
        : (totM > 0 ? (Math.round(freeM) + " MiB free") : "-- MiB free");
    }
    if (bar) {
      var pct = (freeKnown && totM > 0) ? Math.min(100, Math.max(0, (resM / totM) * 100)) : 0;
      bar.style.width = pct.toFixed(1) + "%";
      bar.className = "bar-fill" + (pct > 92 ? " bad" : (pct > 82 ? " warn" : ""));
    }
    if ($("hud-sys-sub")) {
      var fwStr = s.fw_version ? String(s.fw_version).replace(/\s*\(known\)$/i, "") : "--";
      var sysBits = [
        s.console_model || "PS5",
        "FW " + fwStr
      ];
      if (!isIdle && s.adapter && s.adapter !== "none") sysBits.push(String(s.adapter));
      $("hud-sys-sub").textContent = sysBits.join(" \u00b7 ");
    }

    if ($("hud-diet")) $("hud-diet").classList.toggle("hidden", !s.mem_diet_active);
    if ($("hud-oom")) $("hud-oom").classList.toggle("hidden", !s.oom_fallback_triggered);
    if ($("hud-fg-oom")) $("hud-fg-oom").classList.toggle("hidden", !s.fg_oom_disabled);

    renderReadiness(s);

    var pacerStrip = $("fg-pacer-strip");
    if (pacerStrip) {
      var detLabel = s.fg_pacer_detail ? String(s.fg_pacer_detail) : (s.flip_pacer_active ? "standby" : "inactive");
      var hasGen = Number(s.fg_flips_presented || gpu.fg_flips_presented || 0) > 0;
      var liveGen = hasGen && Number(gpu.generated_fps || 0) > 0;
      if (/^presenting /i.test(detLabel) && !liveGen) {
        detLabel = hasGen ? "No recent generated frames" : "Waiting for first generated frame";
      }
      var detLow = detLabel.toLowerCase();
      var hz = s.display_refresh_hz || 60;
      var hzTag = (s.hdmi_120hz_state === 1 || hz >= 100) ? "120 Hz"
        : (s.hdmi_120hz_state === 2 ? "60 Hz" : (String(hz) + " Hz"));
      var bits = [hzTag];
      if (s.fg_buffers_registered && s.fg_scanout_width && s.fg_scanout_height) {
        bits.push("Game buffer " + String(s.fg_scanout_width) + "x" + String(s.fg_scanout_height) + (s.hdr_active ? " HDR" : ""));
      }
      if (s.of_fg_active) bits.push("Optical Flow");
      bits.push(detLabel);
      if (s.set_flip_rate_hooked && s.flip_rate_clamps > 0) {
        bits.push("RateGuard (" + String(s.flip_rate_clamps) + ")");
      }
      var isWarn = (detLow.indexOf("auto-paused") !== -1 || detLow.indexOf("paused") !== -1 ||
        detLow.indexOf("fallback") !== -1 || detLow.indexOf("err") !== -1 ||
        (s.fg_buffers_registered && s.fg_capture_source && s.fg_capture_source !== "none" && !s.fg_format_matched));
      var isOk = (liveGen && !isWarn && s.fg_buffers_registered && s.fg_capture_source === "swapchain" && s.fg_format_matched);
      pacerStrip.className = "stat-strip mono mt-sm" + (isWarn ? " warn" : (isOk ? " ok" : ""));
      pacerStrip.textContent = bits.join(" \u00b7 ");
    }

    var pm4Blocks = (typeof s.pm4_blocks_inserted === "number") ? s.pm4_blocks_inserted : (gpu.pm4_blocks_inserted || 0);
    if ($("pm4-skip-label")) {
      $("pm4-skip-label").textContent = "PM4: " + String(pm4Blocks) + " blks \u00b7 Skipped: " + (gpu.frames_skipped_original || 0);
    }

    var drs = s.drs || {};
    var diagKey = String(s.title_id || "") + "|" + String(s.adapter || "") + "|" +
      (s.module_injected ? "1" : "0") + "|" + (drs.supported ? "1" : "0");
    if (s.auto_diag) {
      state.autoDiag = s.auto_diag;
      state.autoDiagLoaded = true;
      state.autoDiagKey = diagKey;
      state.autoDiagInFlightKey = "";
    } else if (drs.supported) {
      if (diagKey !== state.autoDiagKey && diagKey !== state.autoDiagInFlightKey) {
        state.autoDiagLoaded = false;
        state.autoDiag = null;
        loadAutoDiag(diagKey, false);
      } else if (!state.autoDiagLoaded && diagKey !== state.autoDiagInFlightKey) {
        loadAutoDiag(diagKey, false);
      }
    } else if (diagKey !== state.autoDiagKey) {
      state.autoDiagKey = diagKey;
      state.autoDiag = null;
      state.autoDiagLoaded = false;
      state.autoDiagInFlightKey = "";
    }
    updateDrsVisibility();

    var mipSlider = $("cfg-mip-bias");
    if (mipSlider) {
      var available = !!s.title_id && drs.mip_bias_supported === true;
      mipSlider.disabled = !available;
      $("mip-bias-status").textContent = !available
        ? "Unavailable. Requires a detected Unreal Engine MipMapLODBias setting."
        : (drs.mip_bias_applied ? "Offset applied to the UE setting. " : "") +
          "0 restores the game setting. Textures may need to reload.";
    }

    if ($("drs-live-label")) {
      $("drs-live-label").textContent = drs.supported
        ? ("Live: " + fmtNum(drs.current_screen_pct || 0, 1) + "% (" + (drs.target_render_w || 0) + "x" + (drs.target_render_h || 0) + ")")
        : "Not active on current game";
    }
    if ($("patch-strip")) {
      $("patch-strip").textContent = "Patches: " + (s.patches_applied || 0) + " applied \u00b7 " + (s.patches_skipped || 0) + " skipped";
    }

    var banner = $("alert-banner");
    if (banner) {
      var msgs = [];
      var rs = s.rest_mode_state || "running";
      var deg = (s.degradation_reason && String(s.degradation_reason).trim()) ? String(s.degradation_reason).trim() : "";
      if (deg) {
        msgs.push(deg);
      } else if (s.oom_fallback_triggered === true) {
        msgs.push("Low Direct Memory: switched to OFF passthrough to stay stable.");
      } else if ((s.target_pid || 0) > 0 && s.module_injected && s.ps5vk_linked === false) {
        msgs.push("Safe standby: low Direct Memory - controls disabled to protect game stability.");
      }
      if (rs === "suspending" || rs === "suspended") {
        msgs.push("Rest-mode pause active.");
      }
      if ((s.target_pid || 0) > 0 && !s.module_injected && (s.inject_error || 0) !== 0) {
        msgs.push("Module attach failed (rc " + String(s.inject_error) + "): " +
          (s.inject_detail ? String(s.inject_detail) : "see logs"));
      }
      if (msgs.length > 0) {
        banner.textContent = msgs.join(" \u00b7 ");
        banner.classList.remove("hidden");
      } else {
        banner.classList.add("hidden");
      }
    }

    updateSectionSummaries();
    pushTelemetrySample(s);

    var genChanged = (cfgGen !== null && state.configGeneration !== null && cfgGen !== state.configGeneration);
    if (state.configLoaded && state.configContextKey === "" && !genChanged) {
      state.configContextKey = ctxKey;
      state.configTitleId = curTitle;
    }
    var ctxChanged = (state.configContextKey !== "" && ctxKey !== state.configContextKey);
    if (!state.configLoaded) {
      if (!state.configSyncInFlight) {
        loadConfig({ silent: true, contextKey: ctxKey, titleId: curTitle, isContextSwitch: false });
      }
    } else if ((ctxChanged || genChanged || reconnected) && !state.saveInFlight) {
      if (!state.dirty) {
        if (!state.configSyncInFlight) {
          loadConfig({ silent: true, contextKey: ctxKey, titleId: curTitle, isContextSwitch: ctxChanged });
        }
      } else if (!state.configSyncPending) {
        state.configSyncPending = true;
        setDirty(true);
        showToast(ctxChanged
          ? "Active game changed \u2014 click Revert to load its settings"
          : "Settings changed on PS5 \u2014 click Revert to sync", "warn");
      }
    }
    if (reconnected) {
      loadBackends();
      if (isDetailsOpen("acc-diag") && !state.logPaused) loadLogs();
      if (isDetailsOpen("acc-probe")) {
        loadProbeResult();
        loadProfiles();
      }
    }
    renderCrimson(s);
  }

  function renderOfflineConn() {
    state.wasOffline = true;
    renderPowerOff(null);
    var conn = $("conn-pill");
    if (conn) {
      if (state.lastStatusOkMs > 0) {
        var ageSec = Math.max(0, Math.floor((Date.now() - state.lastStatusOkMs) / 1000));
        conn.textContent = "Offline (last ok " + String(ageSec) + "s ago)";
      } else {
        conn.textContent = "Offline";
      }
      conn.className = "conn bad";
    }
  }

  function pollStatus(opts) {
    opts = opts || {};
    if (opts.periodic && state.statusInFlight) {
      return;
    }
    if (!opts.periodic && state.statusAbortCtrl && typeof state.statusAbortCtrl.abort === "function") {
      try { state.statusAbortCtrl.abort(); } catch (e) {}
    }
    var ctrl = null;
    if (typeof AbortController === "function") {
      try { ctrl = new AbortController(); } catch (e) { ctrl = null; }
    }
    var reqSeq = ++state.statusReqSeq;
    state.statusInFlight = true;
    state.statusAbortCtrl = ctrl;
    apiFetch("/api/status", { timeoutMs: 4000, abortCtrl: ctrl }).then(function (s) {
      if (reqSeq === state.statusReqSeq) {
        state.statusInFlight = false;
        state.statusAbortCtrl = null;
      }
      if (reqSeq !== state.statusReqSeq || reqSeq < state.statusAppliedSeq) {
        return;
      }
      if (!s || typeof s !== "object" || typeof s.lifecycle_state !== "string") {
        if (reqSeq === state.statusReqSeq) {
          renderOfflineConn();
        }
        return;
      }
      state.statusAppliedSeq = reqSeq;
      state.lastStatusOkMs = Date.now();
      renderStatus(s);
    }).catch(function () {
      if (reqSeq === state.statusReqSeq) {
        state.statusInFlight = false;
        state.statusAbortCtrl = null;
      }
      if (reqSeq !== state.statusReqSeq || reqSeq < state.statusAppliedSeq) {
        return;
      }
      renderOfflineConn();
    });
  }

  /* ---------------- Config Form Sync ---------------- */
  function currentStatusContext() {
    var s = state.status;
    if (!s) return { contextKey: "", titleId: "" };
    var isIdle = (s.lifecycle_state === "idle" || (!s.title_id && !s.target_pid));
    var tid = isIdle ? "" : String(s.title_id || "");
    return {
      contextKey: isIdle ? "idle" : (tid + "|" + String(s.target_pid || 0)),
      titleId: tid
    };
  }

  function renderConfig(c, meta) {
    if (!c || typeof c !== "object") return;
    meta = meta || {};
    state.config = c;
    state.configLoaded = true;
    state.configSyncPending = false;
    if (typeof c.generation === "number" && isFinite(c.generation)) {
      state.configGeneration = c.generation;
    }
    if (typeof meta.contextKey === "string" && meta.contextKey !== "") {
      state.configContextKey = meta.contextKey;
      state.configTitleId = (typeof meta.titleId === "string") ? meta.titleId : "";
    } else if (state.status) {
      var curCtx = currentStatusContext();
      state.configContextKey = curCtx.contextKey;
      state.configTitleId = curCtx.titleId;
    }
    var cid = c.custom_backend_id ? String(c.custom_backend_id).trim() : "";
    if (c.upscaler === "custom_ml" && isDlssPresetId(cid)) {
      state.uiUpscalerMode = "dlss";
      state.dlssPreset = cid.toLowerCase();
    } else {
      state.uiUpscalerMode = c.upscaler || "off";
      if (isDlssPresetId(cid)) state.dlssPreset = cid.toLowerCase();
      state.dlssManagerOpen = false;
    }
    setActiveButtons("upscaler-choices", "data-upscaler", state.uiUpscalerMode);
    if ($("cfg-custom-backend")) $("cfg-custom-backend").value = cid;
    var upInp = $("ml-upload-id");
    if (upInp && !upInp.value.trim() && cid) {
      upInp.value = cid;
    }
    updateCustomMlPanel();
    updateDlssUi();
    renderBackendsList();

    setActiveButtons("fg-mult-choices", "data-mult", c.fg_multiplier || 2);
    updateFgMotionVisibility();
    $("cfg-antilag").checked = c.fg_antilag !== false && c.fg_antilag !== 0;
    $("cfg-hud").checked = c.fg_hud_protect !== false && c.fg_hud_protect !== 0;
    $("cfg-gta-hud").checked = !!c.gta_hud_detail;
    $("cfg-cfx-edge").checked = !!c.cfx_edge;
    var it = c.cfx_osd_items || 3;
    $("cfg-osd-fps").checked = !!(it & 1);
    $("cfg-osd-temp").checked = !!(it & 2);
    $("cfg-osd-res").checked = !!(it & 4);
    $("cfg-osd-big").checked = !!c.cfx_osd_big;
    $("cfg-adaptive").checked = !!c.adaptive_fg;
    $("cfg-recon").checked = !!c.reconstruct_1800;
    $("cfg-int8-post").checked = !!c.fsr_int8_optimized;
    $("cfg-low-latency").dataset.edited = "no";
    $("cfg-low-latency").checked = !!c.fg_low_latency || (!!c.gta_low_latency &&
      state.configTitleId === "PPSA38500" && (state.status || {}).console_model_id === 1);
    updateFgMotionVisibility();
    if ($("cfg-force-120hz")) $("cfg-force-120hz").checked = !!c.force_120hz;

    setActiveButtons("quality-choices", "data-quality", c.quality_preset || "quality");
    updateQualityVisibility();
    if ($("cfg-drs-override")) $("cfg-drs-override").checked = !!c.drs_override_enabled;
    if ($("cfg-drs-min")) $("cfg-drs-min").value = Math.round(c.drs_min_pct || 50);
    if ($("cfg-drs-max")) $("cfg-drs-max").value = Math.round(c.drs_max_pct || 75);
    var rscale = Math.round(c.render_scale_pct || 0);
    state.drsFixedMode = (rscale >= 33);
    if ($("cfg-render-scale")) $("cfg-render-scale").value = state.drsFixedMode ? rscale : 67;
    updateDrsVisibility();

    if ($("cfg-rcas-enabled")) $("cfg-rcas-enabled").checked = !!c.rcas_enabled;
    if ($("cfg-color-grade")) $("cfg-color-grade").checked = !!c.color_grade_enabled;
    if ($("cfg-rcas-sharp")) $("cfg-rcas-sharp").value = c.rcas_sharpness != null ? c.rcas_sharpness : 0.35;
    if ($("cfg-split-compare")) {
      var sp = parseInt(c.split_compare_pct, 10);
      if (isNaN(sp) || sp < 0) sp = 0;
      if (sp > 99) sp = 99;
      $("cfg-split-compare").value = sp;
    }
    if ($("cfg-skip-orig")) $("cfg-skip-orig").checked = !!c.skip_original_upscaler;

    if ($("cfg-jitter-x")) $("cfg-jitter-x").checked = !!c.jitter_flip_x;
    if ($("cfg-jitter-y")) $("cfg-jitter-y").checked = !!c.jitter_flip_y;
    if ($("cfg-depth-inv")) $("cfg-depth-inv").checked = !!c.depth_inverted;
    if ($("cfg-mv-jit")) $("cfg-mv-jit").checked = !!c.mv_jittered;
    if ($("cfg-mv-disp")) $("cfg-mv-disp").checked = !!c.mv_display_res;
    if ($("cfg-mv-x")) $("cfg-mv-x").value = c.mv_scale_x != null ? c.mv_scale_x : 1.0;
    if ($("cfg-mv-y")) $("cfg-mv-y").value = c.mv_scale_y != null ? c.mv_scale_y : 1.0;
    if ($("cfg-exposure-mode")) $("cfg-exposure-mode").value = c.exposure_mode || "auto_smooth";
    if ($("cfg-exposure-bias")) {
      $("cfg-exposure-bias").value = c.exposure_bias != null ? c.exposure_bias : 1.0;
      $("cfg-exposure-bias").dataset.edited = "no";
    }
    if ($("cfg-reactive-scale")) $("cfg-reactive-scale").value = c.reactive_scale != null ? c.reactive_scale : 1.0;
    if ($("cfg-mip-bias")) $("cfg-mip-bias").value = c.mip_lod_bias_offset != null ? c.mip_lod_bias_offset : 0.0;

    if ($("cfg-log-level")) $("cfg-log-level").value = c.log_level || "info";

    updateSliderLabels();
    setDirty(false);
    updateConfigActionLocks();
  }

  function updateSliderLabels() {
    if ($("cfg-drs-min") && $("cfg-drs-max")) {
      var dmin = Number($("cfg-drs-min").value);
      var dmax = Number($("cfg-drs-max").value);
      if (dmin > dmax) {
        dmax = dmin;
        $("cfg-drs-max").value = dmax;
      }
      if ($("val-drs-min")) $("val-drs-min").textContent = dmin + "%";
      if ($("val-drs-max")) $("val-drs-max").textContent = dmax + "%";
    }
    if ($("cfg-render-scale")) {
      var rs = Number($("cfg-render-scale").value);
      if ($("val-render-scale")) $("val-render-scale").textContent = state.drsFixedMode ? (rs + "%") : "Auto";
      var autoBtn = $("btn-drs-auto");
      if (autoBtn) autoBtn.classList.toggle("active", !state.drsFixedMode);
    }
    if ($("cfg-rcas-sharp") && $("val-rcas-sharp")) {
      $("val-rcas-sharp").textContent = Number($("cfg-rcas-sharp").value).toFixed(2);
    }
    if ($("cfg-split-compare")) {
      var spVal = parseInt($("cfg-split-compare").value, 10) || 0;
      if (spVal < 0) spVal = 0;
      if (spVal > 99) spVal = 99;
      if ($("val-split-compare")) {
        $("val-split-compare").textContent = spVal > 0 ? (String(spVal) + "%") : "OFF";
      }
      if ($("btn-split-off")) $("btn-split-off").classList.toggle("active", spVal === 0);
      if ($("btn-split-50")) $("btn-split-50").classList.toggle("active", spVal === 50);
    }
    if ($("cfg-exposure-bias") && $("val-exposure-bias")) {
      $("val-exposure-bias").textContent = Number($("cfg-exposure-bias").value).toFixed(2);
    }
    if ($("cfg-reactive-scale") && $("val-reactive-scale")) {
      $("val-reactive-scale").textContent = Number($("cfg-reactive-scale").value).toFixed(2);
    }
    if ($("cfg-mip-bias") && $("val-mip-bias")) {
      $("val-mip-bias").textContent = Number($("cfg-mip-bias").value).toFixed(2);
    }
  }

  function collectConfigPayload() {
    var c = state.config || {};
    var rs = (state.drsFixedMode && $("cfg-render-scale")) ? Number($("cfg-render-scale").value) : 0;
    if (rs > 0 && rs < 33) rs = 33;
    var isDlssUi = (state.uiUpscalerMode === "dlss");
    var upVal = isDlssUi ? "custom_ml" : (c.upscaler || "fsr31");
    var backendId = isDlssUi
      ? (state.dlssPreset === "dlss_k" ? "dlss_k" : "dlss_e")
      : ($("cfg-custom-backend") ? $("cfg-custom-backend").value.trim() : (c.custom_backend_id || ""));
    var expEl = $("cfg-exposure-bias");
    var expEdited = !!(expEl && expEl.dataset && expEl.dataset.edited === "yes");

    /* Preserve pruned backend fields safely from server config without clobbering */
    return {
      upscaler: upVal,
      custom_backend_id: backendId,
      fg_mode: (!isMotionAllowed() && c.fg_mode === "motion") ? "fsr3_fg" : (c.fg_mode || "off"),
      fg_multiplier: c.fg_multiplier || 2,
      fg_hud_protect: $("cfg-hud").checked,
      fg_antilag: $("cfg-antilag").checked,
      gta_hud_detail: $("cfg-gta-hud").checked,
      cfx_edge: $("cfg-cfx-edge").checked,
      cfx_osd: c.cfx_osd || 0,
      cfx_osd_items: (($("cfg-osd-fps").checked ? 1 : 0) | ($("cfg-osd-temp").checked ? 2 : 0) | ($("cfg-osd-res").checked ? 4 : 0)) || 1,
      cfx_osd_big: $("cfg-osd-big").checked,
      adaptive_fg: !!state.configTitleId && $("cfg-adaptive").checked,
      reconstruct_1800: !!state.configTitleId && $("cfg-recon").checked,
      fsr_int8_optimized: $("cfg-int8-post").checked,
      fg_low_latency: !!state.configTitleId && $("cfg-low-latency").checked &&
        (!c.gta_low_latency || !!c.fg_low_latency || $("cfg-low-latency").dataset.edited === "yes"),
      gta_low_latency: !!c.gta_low_latency && (state.configTitleId !== "PPSA38500" ||
        (state.status || {}).console_model_id !== 1 || $("cfg-low-latency").checked),
      fg_auto_disable_oom: c.fg_auto_disable_oom != null ? !!c.fg_auto_disable_oom : true,
      force_120hz: $("cfg-force-120hz") ? $("cfg-force-120hz").checked : !!c.force_120hz,
      quality_preset: c.quality_preset || "quality",
      drs_override_enabled: $("cfg-drs-override") ? $("cfg-drs-override").checked : !!c.drs_override_enabled,
      drs_min_pct: $("cfg-drs-min") ? Number($("cfg-drs-min").value) : (c.drs_min_pct || 50),
      drs_max_pct: $("cfg-drs-max") ? Number($("cfg-drs-max").value) : (c.drs_max_pct || 75),
      render_scale_pct: rs,
      rcas_enabled: $("cfg-rcas-enabled") ? $("cfg-rcas-enabled").checked : !!c.rcas_enabled,
      rcas_sharpness: $("cfg-rcas-sharp") ? Number($("cfg-rcas-sharp").value) : (c.rcas_sharpness != null ? c.rcas_sharpness : 0.35),
      split_compare_pct: $("cfg-split-compare") ? (parseInt($("cfg-split-compare").value, 10) || 0) : (c.split_compare_pct || 0),
      color_grade_enabled: $("cfg-color-grade") ? $("cfg-color-grade").checked : (c.color_grade_enabled != null ? !!c.color_grade_enabled : false),
      contrast: c.contrast != null ? Number(c.contrast) : 1.0,
      saturation: c.saturation != null ? Number(c.saturation) : 1.0,
      skip_original_upscaler: $("cfg-skip-orig") ? $("cfg-skip-orig").checked : !!c.skip_original_upscaler,
      gpu_timestamps_enabled: c.gpu_timestamps_enabled != null ? !!c.gpu_timestamps_enabled : true,
      preserve_output_alpha: c.preserve_output_alpha != null ? !!c.preserve_output_alpha : true,
      jitter_flip_x: $("cfg-jitter-x") ? $("cfg-jitter-x").checked : !!c.jitter_flip_x,
      jitter_flip_y: $("cfg-jitter-y") ? $("cfg-jitter-y").checked : !!c.jitter_flip_y,
      depth_inverted: $("cfg-depth-inv") ? $("cfg-depth-inv").checked : !!c.depth_inverted,
      mv_jittered: $("cfg-mv-jit") ? $("cfg-mv-jit").checked : !!c.mv_jittered,
      mv_display_res: $("cfg-mv-disp") ? $("cfg-mv-disp").checked : !!c.mv_display_res,
      mv_scale_x: $("cfg-mv-x") ? Number($("cfg-mv-x").value) : (c.mv_scale_x != null ? c.mv_scale_x : 1.0),
      mv_scale_y: $("cfg-mv-y") ? Number($("cfg-mv-y").value) : (c.mv_scale_y != null ? c.mv_scale_y : 1.0),
      exposure_mode: $("cfg-exposure-mode") ? $("cfg-exposure-mode").value : (c.exposure_mode || "auto_smooth"),
      exposure_bias: expEdited ? Number(expEl.value) : (c.exposure_bias != null ? Number(c.exposure_bias) : 1.0),
      reactive_scale: $("cfg-reactive-scale") ? Number($("cfg-reactive-scale").value) : (c.reactive_scale != null ? c.reactive_scale : 1.0),
      mip_lod_bias_offset: $("cfg-mip-bias") && !$("cfg-mip-bias").disabled ? Number($("cfg-mip-bias").value) : (c.mip_lod_bias_offset != null ? c.mip_lod_bias_offset : 0.0),
      mem_diet_mode: c.mem_diet_mode || "auto",
      oom_fallback_passthrough: c.oom_fallback_passthrough != null ? !!c.oom_fallback_passthrough : true,
      enable_game_patches: c.enable_game_patches != null ? !!c.enable_game_patches : true,
      rest_mode_auto_pause: c.rest_mode_auto_pause != null ? !!c.rest_mode_auto_pause : true,
      auto_launch: c.auto_launch != null ? !!c.auto_launch : true,
      http_lan_enabled: c.http_lan_enabled != null ? !!c.http_lan_enabled : true,
      log_level: $("cfg-log-level") ? $("cfg-log-level").value : (c.log_level || "info"),
      http_port: c.http_port ? (parseInt(c.http_port, 10) || 8568) : 8568
    };
  }

  function buildSaveSnapshot(extra) {
    var ctx = state.configContextKey || "";
    var tid = state.configTitleId || "";
    var payload = collectConfigPayload();
    if (ctx !== "") {
      payload.expected_title_id = tid;
    }
    if (state.configGeneration !== null) {
      payload.expected_generation = state.configGeneration;
    }
    if (extra) {
      for (var k in extra) {
        if (Object.prototype.hasOwnProperty.call(extra, k)) payload[k] = extra[k];
      }
    }
    return {
      payload: payload,
      contextKey: ctx,
      titleId: tid,
      editVersion: state.editVersion || 0
    };
  }

  function queueSave(extra) {
    /* Capture the full payload and edit version now. Later form edits must not
     * leak into a queued Split Compare save or be cleared by its response. */
    state.pendingSave = buildSaveSnapshot(extra);
  }

  function loadConfig(opts) {
    opts = opts || {};
    if (opts.revert && state.saveInFlight) {
      state.pendingSave = null;
      state.pendingRevert = { contextKey: opts.contextKey, titleId: opts.titleId };
      updateConfigActionLocks();
      return;
    }
    var reqSeq = ++state.configReqSeq;
    if (opts.revert) {
      state.pendingSave = null;
      state.pendingRevert = null;
    }
    if (opts.isContextSwitch || opts.revert) {
      state.configSyncSeq = reqSeq;
      state.configSyncInFlight = true;
      updateConfigActionLocks();
    }
    var metaCtx = opts.contextKey;
    var metaTitle = opts.titleId;
    if (opts.revert && typeof metaCtx !== "string") {
      var cur = currentStatusContext();
      metaCtx = cur.contextKey;
      metaTitle = cur.titleId;
    }
    apiFetch("/api/config", { timeoutMs: 5000 }).then(function (c) {
      if (reqSeq === state.configSyncSeq) {
        state.configSyncInFlight = false;
      }
      if (reqSeq < state.configAppliedSeq) {
        updateConfigActionLocks();
        return;
      }
      if (!c || typeof c !== "object" || typeof c.upscaler !== "string") {
        updateConfigActionLocks();
        if (!opts.silent) showToast("Load config failed: invalid payload", "err");
        return;
      }
      if (!opts.revert && state.saveInFlight) {
        updateConfigActionLocks();
        return;
      }
      if (!opts.revert && state.dirty) {
        state.configAppliedSeq = reqSeq;
        state.configSyncPending = true;
        setDirty(true, true);
        updateConfigActionLocks();
        showToast(opts.silent
          ? "Settings changed \u2014 unsaved edits kept; click Revert to sync"
          : "Unsaved edits kept \u2014 click Revert to reload settings", "warn");
        return;
      }
      state.configAppliedSeq = reqSeq;
      state.pendingSave = null;
      renderConfig(c, { contextKey: metaCtx, titleId: metaTitle });
      if (opts.revert) showToast("Reverted unsaved changes");
    }).catch(function (e) {
      if (reqSeq === state.configSyncSeq) {
        state.configSyncInFlight = false;
      }
      updateConfigActionLocks();
      if (!opts.silent) showToast("Load config failed: " + e.message, "err");
    });
  }

  function sendSave(extra, queued) {
    var snap = queued || buildSaveSnapshot(extra);
    var ctx = snap.contextKey || "";
    var tid = snap.titleId || "";
    var payload = snap.payload;
    /* A queued snapshot keeps its own fields; only generation advances after
     * the previous save completed. */
    if (state.configGeneration !== null) {
      payload.expected_generation = state.configGeneration;
    }
    var reqSeq = ++state.configReqSeq;
    var sendEditVersion = (typeof snap.editVersion === "number")
      ? snap.editVersion : (state.editVersion || 0);
    state.saveInFlight = true;
    updateConfigActionLocks();
    apiFetch("/api/config", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(payload),
      timeoutMs: 6000
    }).then(function (res) {
      state.saveInFlight = false;
      if (state.pendingRevert) {
        var rv = state.pendingRevert;
        state.pendingRevert = null;
        state.pendingSave = null;
        updateConfigActionLocks();
        loadConfig({ revert: true, contextKey: rv.contextKey, titleId: rv.titleId });
        return;
      }
      var applied = false;
      var editedDuringSave = false;
      if (reqSeq >= state.configAppliedSeq) {
        state.configAppliedSeq = reqSeq;
        applied = true;
        if (res && typeof res.generation === "number" && isFinite(res.generation)) {
          state.configGeneration = res.generation;
          if (state.config && typeof state.config === "object") {
            state.config.generation = res.generation;
          }
        }
        editedDuringSave = (state.editVersion || 0) !== sendEditVersion;
        if (editedDuringSave) {
          setDirty(true, true);
          updateConfigActionLocks();
        } else if (state.pendingSave) {
          updateConfigActionLocks();
        } else {
          renderConfig(res, { contextKey: ctx, titleId: tid });
          showToast(res && res.clamped ? "Applied (values clamped)" : "Settings applied",
            res && res.clamped ? "warn" : "");
        }
      } else {
        state.pendingSave = null;
        updateConfigActionLocks();
      }
      if (applied) {
        var pending = state.pendingSave;
        if (pending) {
          state.pendingSave = null;
          var ctxOk = (pending.contextKey || "") === (state.configContextKey || "") &&
            (pending.titleId || "") === (state.configTitleId || "");
          if (state.status) {
            var curCtx = currentStatusContext();
            if (curCtx.contextKey !== pending.contextKey) ctxOk = false;
          }
          if (ctxOk) {
            sendSave(null, pending);
            return;
          }
          state.configSyncPending = true;
          setDirty(true, true);
          updateConfigActionLocks();
          showToast("Active game changed \u2014 queued change not applied; click Revert to sync", "warn");
        }
        if (editedDuringSave) {
          showToast("Settings applied; newer edits kept", "warn");
        }
      }
      if (!state.saveInFlight && !state.pendingSave) {
        pollStatus();
      }
    }).catch(function (e) {
      state.saveInFlight = false;
      if (state.pendingRevert) {
        var rv2 = state.pendingRevert;
        state.pendingRevert = null;
        state.pendingSave = null;
        updateConfigActionLocks();
        loadConfig({ revert: true, contextKey: rv2.contextKey, titleId: rv2.titleId });
        return;
      }
      state.pendingSave = null;
      updateConfigActionLocks();
      if (e && e.status === 409) {
        if (!state.dirty) {
          var ctx2 = currentStatusContext();
          loadConfig({ silent: true, contextKey: ctx2.contextKey, titleId: ctx2.titleId, isContextSwitch: true });
          showToast("Active game or settings changed \u2014 reloaded current settings", "warn");
        } else {
          state.configSyncPending = true;
          setDirty(true, true);
          showToast("Active game or settings changed \u2014 click Revert before applying", "warn");
        }
        return;
      }
      showToast("Save failed: " + e.message, "err");
    });
  }

  function saveConfig(extra) {
    if (!state.configLoaded || !state.config) {
      showToast("Settings not loaded yet \u2014 wait for connection before applying", "warn");
      return;
    }
    if (state.configSyncInFlight) {
      showToast("Syncing settings for active game \u2014 try again", "warn");
      return;
    }
    if (state.saveInFlight) {
      queueSave(extra);
      return;
    }
    sendSave(extra, null);
  }

  function safeResetOff() {
    state.pendingSave = null;
    var reqSeq = ++state.configReqSeq;
    apiFetch("/api/safe-reset", { method: "POST", timeoutMs: 6000 }).then(function (res) {
      if (reqSeq >= state.configAppliedSeq) {
        state.configAppliedSeq = reqSeq;
        renderConfig(res);
      }
      showToast("Safe Reset: Upscaler & FG set to OFF", "warn");
      pollStatus();
    }).catch(function (e) {
      showToast("Safe Reset failed: " + e.message, "err");
    });
  }

  /* The daemon refuses with 409 while a game is open, even if this page is stale. */
  function renderPowerOff(s) {
    var b = $("btn-power-off");
    if (!b) return;
    b.disabled = !s || s.game_open !== false;
    b.title = b.disabled ? "Close the game to turn off CrimsonFX" : "Shuts down CrimsonFX on the PS5";
  }

  function powerOff() {
    if (!state.status || state.status.game_open !== false) {
      showToast("Close the game to turn off CrimsonFX", "warn");
      return;
    }
    if (!window.confirm((window.cfxT || String)("Turn off CrimsonFX? To use it again, send the ELF."))) return;
    apiFetch("/api/power-off", { method: "POST", timeoutMs: 6000 }).then(function () {
      renderPowerOff(null);
      showToast("CrimsonFX is off. Send the ELF again to use it.", "warn");
    }).catch(function (e) {
      showToast(e.message, "err");
    });
  }

  /* CrimsonFX: o PS5 confere tudo de novo; aqui e so para mostrar o passo certo. [classe, texto] */
  function crimsonName(t) { return t === "1440" ? "1440p" : (t === "4k" ? "4K" : "OFF"); }

  /* o Desempenho original sai em 1080p ou em 4K, conforme a versao do jogo */
  function perfName(c) { return c.output === "3840x2160" ? "4K" : "1080p"; }

  /* imagem original do jogo, com os geradores liberados */
  function isOrig(c) { return c.state === "perf" || c.state === "ready" || c.state === "qual"; }

  /* em que modo o jogo esta e se a imagem e a original dele ou a nossa */
  function crimsonMode(c) {
    if (c.state === "on") return c.target === "4k" ? "CrimsonFX 4K" : "CrimsonFX 1440p";
    if (c.state === "perf") return "Performance, game original";
    if (c.state === "ready" || (c.target === "off" && c.render === "2272x1280")) return "Balanced, game original";
    if (c.state === "qual") return "Quality, game original";
    return "Image";
  }

  function crimsonLive(c) {
    var goal = crimsonName(c.target), plan = c.plan && c.plan !== "off" ? crimsonName(c.plan) : "";
    if (plan && c.state === "no_game") return ["warn", plan + " chosen. Now open the game in Balanced"];
    if (plan && (c.state === "loading" || c.state === "need_eq" || c.state === "ready")) return ["warn", plan + " chosen. Now set the game to Balanced and wait 5 seconds"];
    if (c.state === "on") return ["ok", "Working: " + c.render + " to " + c.output];
    if (plan && c.state === "perf") return ["ok", "Generators unlocked in " + perfName(c) + ". " + plan + " is saved: turn the generator OFF and go to Balanced to use it."];
    if (c.state === "perf") return ["ok", "Game original, nothing changed (Performance, " + perfName(c) + "). Generators unlocked."];
    if (c.state === "menu" && !crimsonLeftOld(c)) return ["warn", goal + " is ready. Go to Balanced, then back to Performance: " + c.left + " s left"];
    if (c.state === "menu") return ["warn", goal + " is ready. Switch to Performance in the game menu: " + c.left + " s left"];
    if (c.state === "left") return ["warn", goal + " is paused: the game left Performance. Generator turned off."];
    if (c.state === "wrong") return ["warn", "This game version is not supported. Nothing was changed."];
    if (c.state === "error") return ["warn", "The game could not be restored. Close it and restart the PS5."];
    if (c.state === "no_game") return ["", "Waiting for the game..."];
    if (c.state === "loading") return ["", "Game found, loading..."];
    if (c.state === "ready") return ["ok", "Game original, nothing changed (Balanced). Generators unlocked."];
    if (c.state === "qual") return ["ok", "Game original, nothing changed (Quality). Generators unlocked."];
    if (c.note === "cleaned") return ["warn", "An older change was cleaned up. Go to Quality, then back to Balanced."];
    if (c.note === "timeout") return ["warn", "Time ran out, so it was turned off. Go to Quality, then back to Balanced."];
    if (c.note === "failed") return ["warn", "The change failed and was undone. Set the game to Balanced to try again."];
    if (c.note === "off" && c.output === "2560x1440")
      return ["warn", "Almost off: the picture is still " + c.output + ". Switch the graphics mode in the game menu."];
    if (c.note === "off") return ["", "Off. Switch the graphics mode in the game menu to go back to normal."];
    return ["", "Off"];
  }

  /* trocou 1440p por 4K (ou o contrario) sem sair do Desempenho: o jogo ainda mostra o tamanho antigo */
  function crimsonLeftOld(c) {
    return c.render === "2272x1280" || (c.target === "1440" ? c.output === "2560x1440" : c.output === "3840x2160");
  }

  /* os tres passos, cada um feito ou nao; a pessoa pode comecar por qualquer um dos dois primeiros */
  function crimsonSteps(c) {
    var on = c.state === "on", chosen = c.target !== "off" || (c.plan || "off") !== "off";
    var past = on || c.state === "left" || (c.state === "menu" && crimsonLeftOld(c));
    return [chosen, past || c.state === "ready", on];
  }

  function crimsonAllowed(s, to) {
    var c = s && s.crimson, cfg = state.config || {}, plan = (c && c.plan) || "off";
    if (!c || (cfg.fg_mode && cfg.fg_mode !== "off") || c.locked || c.state === "wrong" || c.state === "error") return false;
    if (to === "off") return c.target !== "off" || plan !== "off";
    if (c.state === "menu") return false;
    return to !== plan && !(plan === "off" && to === c.target);
  }

  function packFits(s) {
    var p = s && s.hw && s.hw.pack, c = (s && s.crimson) || {};
    return !!p && p === (isOrig(c) ? c.output : (c.target === "1440" ? "2560x1440" : "3840x2160"));
  }

  function packNote(s) {
    if (!s.crimson.gate) return "Wait 5 seconds in any graphics mode of the game to unlock the generators.";
    if (packFits(s)) return "";
    return "No LSFG 4 file for " + (isOrig(s.crimson) ? perfName(s.crimson) : (s.crimson.target === "1440" ? "1440p" : "4K")) + " yet. Send one below, or use FSR 3.1 FG.";
  }

  function packLabel(p) { return (p.h === 2160 ? "4K" : p.h + "p") + " " + p.flow + "%"; }

  function packUsable(s, p) {
    var t = s.crimson.target;
    return p.h === (t === "4k" ? 2160 : (t === "1440" ? 1440 : (isOrig(s.crimson) ? (perfName(s.crimson) === "4K" ? 2160 : 1080) : 0)));
  }

  function packSize(p) { return p.h === 2160 ? "4K" : p.h + "p"; }

  function renderPacks(s) {
    var k = s && s.packs, box = $("pack-choices"), lsfg = (state.config || {}).fg_mode === "lsfg4", act = "", h = "", kept = "";
    if (!k || !box) return;
    if (state.packPick && (state.packPick === k.sel || lsfg)) state.packPick = null;
    var cur = state.packPick || k.sel, use = k.list.filter(function (p) { return packUsable(s, p); });
    k.list.forEach(function (p) { if (p.name === k.active) act = packLabel(p); });
    if (use.length > 1) {
      h = '<button type="button" class="seg-btn' + (cur === "auto" ? " active" : "") + '" data-pack="auto"' + (lsfg ? " disabled" : "") + "><span>Auto</span></button>";
      use.forEach(function (p) {
        h += '<button type="button" class="seg-btn' + (cur === p.name ? " active" : "") + '" data-pack="' + p.name + '" title="' + p.name + '"' + (lsfg ? " disabled" : "") + "><span>" + packLabel(p) + "</span></button>";
      });
    }
    k.list.forEach(function (p) {
      if (packUsable(s, p)) return;
      kept += "<li><strong>" + packLabel(p) + "</strong> <span>" +
        (p.h === 1080 ? "to use it, leave the resolution OFF and set the game to Performance" : "to use it, change the resolution to " + packSize(p)) + "</span></li>";
    });
    if (state.packHtml !== h) { state.packHtml = h; box.innerHTML = h; }
    if (state.keptHtml !== kept) { state.keptHtml = kept; $("pack-kept").innerHTML = kept; }
    $("pack-kept-title").classList.toggle("hidden", !kept);
    $("pack-active").textContent = act ? "In use: " + act : "";
    $("pack-hint").textContent = lsfg && use.length > 1 ? "To change the file, turn LSFG 4 OFF first." :
      (k.bad ? "Not recognized: " + k.bad + ". Use files made for 1440p or 4K with Lossless Scaling 3.3.0.0." :
        (k.list.length ? "The file must be the same size as the resolution above. CrimsonFX picks it for you." : "No files yet. Make yours with the ps5-fgng builder, then send it here."));
  }

  function sendPack(file) {
    var STEP = 48 * 1024;
    if (!file || !/\.ngp$/i.test(file.name) || file.size > 640 * 1024 || !file.size) {
      showToast("Choose a .ngp file of up to 640 KB", "err");
      return Promise.resolve();
    }
    function part(off) {
      var end = Math.min(off + STEP, file.size);
      return apiFetch("/api/pack/upload?off=" + off + "&last=" + (end === file.size ? 1 : 0), { method: "POST", body: file.slice(off, end), timeoutMs: 15000 })
        .then(function () { return end < file.size ? part(end) : null; });
    }
    return part(0).then(function () { showToast("File sent"); pollStatus(); }).catch(function (e) { showToast(e.message, "err"); });
  }

  /* metricas na TV: o painel e desenhado junto com o quadro do gerador */
  function osdLive(c) {
    if (!c.cfx_osd) return ["", "Off"];
    if (!c.fg_mode || c.fg_mode === "off") return ["warn", "Chosen. It shows on the TV when a generator is ON."];
    return ["ok", "On, together with the generator"];
  }

  function renderOsd() {
    var c = state.config || {};
    if (!$("osd-choices")) return;
    setActiveButtons("osd-choices", "data-osd", c.cfx_osd ? 1 : 0);
    setActiveButtons("osd-corner", "data-corner", c.cfx_osd || state.osdCorner || 1);
    $("sum-osd").textContent = c.cfx_osd ? "ON" : "OFF";
    setStrip("osd-live", state.dirty ? ["", "Press Apply to use these choices"] : osdLive(c));
  }

  function setStrip(id, v) {
    $(id).className = "stat-strip mt-sm" + (v[0] ? " " + v[0] : "");
    if ($(id).textContent !== v[1]) $(id).textContent = v[1];
  }

  function renderCrimson(s) {
    var c = s && s.crimson, h = s && s.hw;
    if (!c || !$("cr-choices")) return;
    var shown = c.plan && c.plan !== "off" ? c.plan : c.target;
    if (state.crPick && (state.crPick === shown || !crimsonAllowed(s, state.crPick))) state.crPick = null;
    ["off", "4k", "1440"].forEach(function (k) {
      setChoiceDisabled("cr-choices", "data-cr", k, k !== shown && !crimsonAllowed(s, k));
    });
    /* o 4K so muda algo na versao 01.000.568; nas novas o Desempenho original ja sai em 4K */
    var k4 = !!c.k4 || shown === "4k", b4 = $("cr-choices").querySelector('[data-cr="4k"]');
    if (b4) b4.classList.toggle("hidden", !k4);
    $("cr-choices").classList.toggle("three", k4);
    $("btn-quick-4k").classList.toggle("hidden", !k4);
    setActiveButtons("cr-choices", "data-cr", state.crPick || shown);
    $("sum-crimson").textContent = crimsonName(shown);
    var done = crimsonSteps(c), now = done.indexOf(false), li = $("cr-steps").children;
    for (var i = 0; i < 3; i++) {
      li[i].className = done[i] ? "done" : (i === now ? "now" : "");
      li[i].firstElementChild.textContent = done[i] ? "\u2713" : String(i + 1);
    }
    ["1440", "4k"].forEach(function (k) { $("btn-quick-" + k).disabled = !crimsonAllowed(s, k); });
    $("fg-quick").classList.toggle("hidden", !!c.gate || shown !== "off");
    setStrip("cr-live", crimsonLive(c));
    var on = state.config && state.config.fg_mode && state.config.fg_mode !== "off";
    $("cr-note").textContent = on ? "To change the resolution, turn the generator OFF first." : (c.locked ? "Unlocks a few seconds after the generator is OFF." : "");
    $("fg-pack-note").textContent = packNote(s);
    renderPacks(s);
    var idle = s.lifecycle_state === "idle";
    $("fg-hdr-tip").classList.toggle("hidden", idle || !on || !!s.fg_buffers_registered || !!(s.gpu && s.gpu.generated_fps > 0));
    if (!h) return;
    if (window.cfxLang) window.cfxLang(h.lang);
    if (idle) {
      $("hud-game").textContent = c.state === "no_game" ? "Waiting for the game..." : "Crimson Desert";
      $("hud-fps").textContent = (c.state === "no_game" || h.fps === null ? "0.0" : h.fps.toFixed(1)) + " FPS";
      $("hud-fps-sub").textContent = c.state === "no_game" ? "No game running" : "On the TV";
    }
    if (idle) {
      $("hud-dmem").textContent = "--";
      $("hud-sys-sub").textContent = "Free memory shows with a generator ON";
      $("hud-diet").classList.add("hidden");
    }
    $("hud-game-sub").textContent = c.state === "no_game" || c.render === "0x0" ? "--" : crimsonMode(c) + ": " + c.render + " to " + c.output;
    $("hud-temp").textContent = "CPU " + (h.cpu ? h.cpu + "\u00b0" : "--") + " SoC " + (h.soc ? h.soc + "\u00b0" : "--");
    $("hud-temp-sub").textContent = h.fan ? "Fan: " + h.fan + "\u00b0C" : "Fan: Auto";
    renderFan(h);
    renderOsd();
    renderReport(s);
    renderPending();
  }

  /* escolhido na tela, mas ainda nao aplicado, em qualquer quadro */
  function pendingCfx() { return !!(state.crPick || state.packPick || state.fanPick); }

  function renderPending() {
    var p = pendingCfx(), t = [];
    if (!state.dirty) {
      $("dirty-state").className = "dirty-state" + (p ? " dirty" : "");
      $("dirty-indicator").textContent = p ? "Not applied yet" : "Synced";
    }
    if (state.crPick) t.push(state.crPick === "off" ? "resolution OFF" : crimsonName(state.crPick));
    if (state.fanPick) t.push("fan " + state.fanPick + "\u00b0C");
    if (state.packPick) t.push("LSFG 4 file");
    if (state.dirty) t.push("options");
    var h = t.length ? ": <span>" + t.join("</span>, <span>") + "</span>" : "";
    if (state.partsHtml !== h) { state.partsHtml = h; $("dirty-parts").innerHTML = h; }
  }

  /* O Aplicar de baixo vale para tudo que foi mudado, em qualquer quadro. */
  function applyAll() {
    var cr = state.crPick, pack = state.packPick, fan = state.fanPick, p = Promise.resolve();
    var other = pendingCfx();
    state.crPick = state.packPick = null;
    if (cr) p = p.then(function () { return postCfx("/api/crimson", cr); });
    if (pack) p = p.then(function () { return postCfx("/api/pack", pack); });
    if (fan) p = p.then(function () { return postCfx("/api/fan", String(fan)); }).then(function () { state.fanPick = null; });
    if (state.dirty || !other) p = p.then(function () { saveConfig(); });
    return p;
  }

  function fanLive(h) {
    if (h.fan_hot) return ["warn", "Too hot, so the fan went back to Auto"];
    if (!h.fan_ok) return ["warn", "The console refused the change, so the fan is on Auto"];
    if (!h.fan) return ["", "Auto: controlled by the console"];
    return h.fan_now === h.fan ? ["ok", "Working: speeds up at " + h.fan + "\u00b0C"] : ["", "Applying " + h.fan + "\u00b0C"];
  }

  function renderFan(h) {
    var r = $("fan-range");
    if (state.fanPick === null || state.fanPick === undefined) r.value = h.fan || 77;
    else if (state.fanPick === h.fan) state.fanPick = null;
    var v = Number(r.value), hot = v > 77;
    $("fan-val").textContent = v + "\u00b0C";
    $("fan-val").className = hot ? "hot" : "";
    $("sum-fan").textContent = h.fan ? h.fan + "\u00b0C" : "Auto";
    setStrip("fan-live", fanLive(h));
  }

  function renderReport(s) {
    var c = s.crimson, h = s.hw, g = s.gpu || {}, d = s.dmem || {}, m = "";
    [["Game", c.state === "no_game" ? "--" : "Crimson Desert (" + c.state + ")"],
      ["Resolution", c.render === "0x0" ? "--" : c.render + " to " + c.output],
      ["Generator", s.fg_mode || "OFF"],
      ["Real / generated FPS", fmtNum(g.real_fps || 0, 1) + " / " + fmtNum(g.generated_fps || 0, 1)],
      ["Average / lowest FPS in this mode", h.avg.toFixed(1) + " / " + h.low.toFixed(1)],
      ["Highest temperature", "CPU " + h.cpu_max + "\u00b0, SoC " + h.soc_max + "\u00b0"],
      ["Fan", h.fan ? h.fan + "\u00b0C" : "Auto"],
      ["Free memory", d.free_mib ? Math.round(d.free_mib) + " MiB" : "--"],
      ["LSFG 4 file", (s.packs && s.packs.active) || "Not found"],
      ["Version", String(s.version || "")]].forEach(function (r) {
      m += "<dt>" + r[0] + "</dt><dd>" + String(r[1]).replace(/[&<>]/g, "") + "</dd>";
    });
    if (state.repHtml !== m) { state.repHtml = m; $("rep-kv").innerHTML = m; }
  }

  function postCfx(url, body) {
    return apiFetch(url, { method: "POST", body: body }).then(pollStatus).catch(function (e) { showToast(e.message, "err"); });
  }

  function viewReport() {
    return apiFetch("/api/report", { timeoutMs: 10000 }).then(function (d) {
      $("rep-full").classList.remove("hidden");
      $("rep-full").textContent = JSON.stringify(d, null, 1);
      return $("rep-full").textContent;
    }).catch(function (e) { showToast(e.message, "err"); });
  }

  function saveLogs() {
    apiFetch("/api/logs").then(function (d) {
      var a = document.createElement("a");
      a.href = URL.createObjectURL(new Blob([(d.lines || []).join("\n") + "\n"], { type: "text/plain" }));
      a.download = "crimsonfx-logs.txt";
      a.click();
      setTimeout(function () { URL.revokeObjectURL(a.href); }, 5000);
    }).catch(function (e) { showToast(e.message, "err"); });
  }

  function applyDrsLive() {
    var dmin = $("cfg-drs-min") ? Number($("cfg-drs-min").value) : 50;
    var dmax = $("cfg-drs-max") ? Number($("cfg-drs-max").value) : 75;
    var rs = (state.drsFixedMode && $("cfg-render-scale")) ? Number($("cfg-render-scale").value) : 0;
    if ($("cfg-drs-override")) $("cfg-drs-override").checked = true;
    saveConfig({
      drs_override_enabled: true,
      drs_min_pct: dmin,
      drs_max_pct: dmax,
      render_scale_pct: rs
    });
  }

  /* ---------------- Profiles ---------------- */
  function firstTitleId(tids, fallback) {
    if (!tids) return fallback || "CUSTOM001";
    var parts = String(tids).split(",");
    for (var i = 0; i < parts.length; i++) {
      var t = parts[i].trim();
      if (/^[A-Za-z0-9][A-Za-z0-9_-]{0,31}$/.test(t)) return t;
    }
    return fallback || "CUSTOM001";
  }

  function loadProfiles() {
    apiFetch("/api/profiles").then(function (data) {
      if (data.profiles_dir && $("profiles-dir-label")) {
        $("profiles-dir-label").textContent = data.profiles_dir;
      }
      var list = data.profiles || [];
      var tbody = $("profiles-tbody");
      if (!tbody) return;
      clearChildren(tbody);
      if (!list.length) {
        var trE = document.createElement("tr");
        var tdE = document.createElement("td");
        tdE.colSpan = 4;
        tdE.className = "dim";
        tdE.textContent = "No profiles found.";
        trE.appendChild(tdE);
        tbody.appendChild(trE);
        return;
      }
      for (var i = 0; i < list.length; i++) {
        var p = list[i];
        var tr = document.createElement("tr");

        var td1 = document.createElement("td");
        var strong = document.createElement("strong");
        strong.textContent = p.game_name || p.id;
        td1.appendChild(strong);
        if (p.active) {
          var ab = document.createElement("span");
          ab.className = "tag tag-ok";
          ab.style.marginLeft = "6px";
          ab.textContent = "ACTIVE";
          td1.appendChild(ab);
        }
        var sub = document.createElement("div");
        sub.className = "mono small dim";
        sub.textContent = (p.title_ids || p.id) + (p.engine ? (" \u00b7 " + p.engine) : "");
        td1.appendChild(sub);

        var td2 = document.createElement("td");
        td2.className = "mono";
        td2.textContent = p.preferred_adapter || "auto";

        var td3 = document.createElement("td");
        var sb = document.createElement("span");
        sb.className = "tag " + (p.source === "custom" ? "tag-acc" : "");
        sb.textContent = p.source || "builtin";
        td3.appendChild(sb);

        var td4 = document.createElement("td");
        var btnEdit = document.createElement("button");
        btnEdit.type = "button";
        btnEdit.className = "btn btn-ghost btn-xs";
        btnEdit.textContent = p.source === "custom" ? "Edit" : "Clone";
        btnEdit.addEventListener("click", (function (prof) {
          return function () { inspectProfile(prof.id, firstTitleId(prof.title_ids, prof.id)); };
        })(p));
        td4.appendChild(btnEdit);

        if (p.source === "custom") {
          var btnDel = document.createElement("button");
          btnDel.type = "button";
          btnDel.className = "btn btn-danger btn-xs";
          btnDel.textContent = "Delete";
          btnDel.addEventListener("click", (function (id) {
            return function () { deleteProfile(id); };
          })(p.id));
          td4.appendChild(btnDel);
        }

        tr.appendChild(td1);
        tr.appendChild(td2);
        tr.appendChild(td3);
        tr.appendChild(td4);
        tbody.appendChild(tr);
      }
    }).catch(function () {});
  }

  function inspectProfile(id, suggestedTargetId) {
    apiFetch("/api/profiles?id=" + encodeURIComponent(id)).then(function (data) {
      var target = suggestedTargetId || id;
      if (target === "*" || target === "default") target = state.lastTitleId || "PPSA00000";
      if ($("prof-title-id")) $("prof-title-id").value = target;
      if ($("prof-content")) $("prof-content").value = data.content || "";
      showToast("Loaded " + id + " into editor");
    }).catch(function (e) {
      showToast("Read profile failed: " + e.message, "err");
    });
  }

  function saveProfile() {
    var tidEl = $("prof-title-id");
    var cEl = $("prof-content");
    var tid = tidEl ? tidEl.value.trim() : "";
    var content = cEl ? cEl.value : "";
    if (!/^[A-Za-z0-9][A-Za-z0-9_-]{0,31}$/.test(tid)) {
      showToast("Invalid TitleID (alphanumeric, _ or - only)", "err");
      return;
    }
    if (!content.trim()) {
      showToast("Profile INI cannot be empty", "err");
      return;
    }
    apiFetch("/api/profiles", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ title_id: tid, content: content })
    }).then(function (res) {
      showToast("Saved " + res.filename + " (" + res.bytes + " B)");
      loadProfiles();
    }).catch(function (e) {
      showToast("Save profile failed: " + e.message, "err");
    });
  }

  function deleteProfile(id) {
    apiFetch("/api/profiles/" + encodeURIComponent(id), { method: "DELETE" }).then(function () {
      showToast("Deleted profile " + id);
      loadProfiles();
    }).catch(function (e) {
      showToast("Delete failed: " + e.message, "err");
    });
  }

  /* ---------------- DCB / T# Auto-Probe ---------------- */
  function renderProbe(p) {
    if (!p) return;
    var st = p.status || "idle";
    if ($("probe-status-pill")) $("probe-status-pill").textContent = st;
    if ($("prb-submits")) $("prb-submits").textContent = p.total_submits || 0;
    if ($("prb-dispatches")) $("prb-dispatches").textContent = p.total_dispatches || 0;
    if ($("prb-tables")) $("prb-tables").textContent = p.total_tables || 0;

    var tech = [];
    if (p.detected_engine) tech.push(String(p.detected_engine));
    if (p.detected_pssr) tech.push("PSSR");
    if (p.detected_fsr2) tech.push("FSR2/3");
    if (p.detected_ue) tech.push("UE4/5");
    if ($("prb-tech")) $("prb-tech").textContent = tech.length ? tech.join(" \u00b7 ") : "Generic";
    if ($("prb-adapter")) $("prb-adapter").textContent = p.suggested_adapter || "--";

    var sumEl = $("probe-summary-text");
    if (sumEl) {
      var dimBits = [];
      if (p.detected_render_w && p.detected_render_h) {
        dimBits.push("Render " + String(p.detected_render_w) + "x" + String(p.detected_render_h));
      }
      if (p.detected_output_w && p.detected_output_h) {
        dimBits.push("Output " + String(p.detected_output_w) + "x" + String(p.detected_output_h));
      }
      var sumLine = (p.summary || "") + (dimBits.length ? ((p.summary ? " \u00b7 " : "") + dimBits.join(" \u2192 ")) : "") + (p.truncated ? " [truncated]" : "");
      if (sumLine) {
        sumEl.textContent = sumLine;
        sumEl.classList.remove("hidden");
      } else {
        sumEl.classList.add("hidden");
      }
    }

    var tbody = $("probe-tbody");
    if (tbody) {
      clearChildren(tbody);
      var cands = p.candidates || [];
      if (!cands.length) {
        var tr0 = document.createElement("tr");
        var td0 = document.createElement("td");
        td0.colSpan = 6;
        td0.className = "dim";
        td0.textContent = (st === "armed" || st === "capturing") ? "Waiting for next frame..." : "No candidates discovered yet.";
        tr0.appendChild(td0);
        tbody.appendChild(tr0);
      } else {
        for (var i = 0; i < cands.length; i++) {
          var c = cands[i];
          var tr = document.createElement("tr");

          var tdRole = document.createElement("td");
          var sp = document.createElement("span");
          sp.className = "tag tag-acc";
          sp.textContent = String(c.role || "unknown").toUpperCase();
          tdRole.appendChild(sp);

          var tdRes = document.createElement("td");
          tdRes.className = "mono";
          tdRes.textContent = String(c.width || 0) + "x" + String(c.height || 0);

          var tdFmt = document.createElement("td");
          tdFmt.className = "mono";
          var fmtTxt = String(c.format_hex || ("0x" + (c.format || 0)));
          if (typeof c.swizzle_mode === "number" && c.swizzle_mode > 0) fmtTxt += " (SW" + String(c.swizzle_mode) + ")";
          tdFmt.textContent = fmtTxt;

          var tdAddr = document.createElement("td");
          tdAddr.className = "mono";
          tdAddr.textContent = String(c.base_addr || "0x0");

          var tdUses = document.createElement("td");
          tdUses.className = "mono";
          tdUses.textContent = String(c.use_count || 0);

          var tdConf = document.createElement("td");
          tdConf.className = "mono";
          tdConf.textContent = String(Math.round((c.confidence || 0) * 100)) + "%";

          tr.appendChild(tdRole);
          tr.appendChild(tdRes);
          tr.appendChild(tdFmt);
          tr.appendChild(tdAddr);
          tr.appendChild(tdUses);
          tr.appendChild(tdConf);
          tbody.appendChild(tr);
        }
      }
    }

    state.lastProbeIni = p.generated_ini || "";
    var iniWrap = $("probe-ini-wrap");
    if (iniWrap) {
      if (state.lastProbeIni) {
        if ($("probe-ini-pre")) $("probe-ini-pre").textContent = state.lastProbeIni;
        iniWrap.classList.remove("hidden");
      } else {
        iniWrap.classList.add("hidden");
      }
    }

    if (st === "armed" || st === "capturing") {
      if (!state.probePolling) {
        state.probePolling = true;
        setTimeout(function () {
          state.probePolling = false;
          loadProbeResult();
        }, 900);
      }
    }
  }

  function loadProbeResult() {
    apiFetch("/api/probe/result").then(renderProbe).catch(function () {});
  }

  function triggerProbe() {
    apiFetch("/api/probe", { method: "POST" }).then(function () {
      showToast("Frame probe armed");
      loadProbeResult();
    }).catch(function (e) {
      showToast("Probe failed: " + e.message, "err");
    });
  }

  function openProfileEditor(tid, content) {
    if ($("acc-diag")) $("acc-diag").open = true;
    if ($("acc-probe")) $("acc-probe").open = true;
    if ($("prof-title-id")) $("prof-title-id").value = tid;
    if ($("prof-content")) $("prof-content").value = content;
    if ($("prof-title-id") && $("prof-title-id").focus) $("prof-title-id").focus();
  }

  function saveProbeProfileDirect() {
    if (!state.lastProbeIni || !state.lastProbeIni.trim()) {
      showToast("Run a frame probe first", "warn");
      return;
    }
    var tid = state.lastTitleId ? state.lastTitleId.trim() : "";
    if (!/^[A-Za-z0-9][A-Za-z0-9_-]{0,31}$/.test(tid)) {
      openProfileEditor("PPSA00000", state.lastProbeIni);
      showToast("No live TitleID — enter TitleID and save", "warn");
      return;
    }
    apiFetch("/api/profiles/" + encodeURIComponent(tid), {
      method: "POST",
      headers: { "Content-Type": "text/plain; charset=utf-8" },
      body: state.lastProbeIni
    }).then(function (res) {
      showToast("Saved probe profile " + (res.filename || (tid + ".ini")));
      loadProfiles();
    }).catch(function (e) {
      showToast("Save probe profile failed: " + e.message, "err");
    });
  }

  /* ---------------- Logs ---------------- */
  function renderLogs() {
    var out = $("log-output");
    if (!out) return;
    var f = state.logFilter;
    var lines = state.lastLogs || [];
    var filtered = [];
    for (var i = 0; i < lines.length; i++) {
      var line = lines[i];
      if (f === "ALL" || line.indexOf(f) !== -1) filtered.push(line);
    }
    out.textContent = filtered.length ? filtered.join("\n") : "(no matching log entries)";
    if (!state.logPaused) out.scrollTop = out.scrollHeight;
  }

  function loadLogs() {
    apiFetch("/api/logs").then(function (data) {
      state.lastLogs = data.lines || [];
      renderLogs();
    }).catch(function () {});
  }

  /* ---------------- Event Wiring ---------------- */
  function on(id, evt, fn) {
    var el = $(id);
    if (el) el.addEventListener(evt, fn);
  }

  function bindEvents() {
    on("btn-safe-reset", "click", safeResetOff);
    on("btn-power-off", "click", powerOff);
    on("btn-drs-auto", "click", function () {
      state.drsFixedMode = false;
      updateSliderLabels();
      setDirty(true);
    });
    on("btn-drs-apply", "click", applyDrsLive);

    on("btn-split-off", "click", function () {
      if ($("cfg-split-compare")) $("cfg-split-compare").value = 0;
      updateSliderLabels();
      saveConfig({ split_compare_pct: 0 });
    });
    on("btn-split-50", "click", function () {
      if ($("cfg-split-compare")) $("cfg-split-compare").value = 50;
      updateSliderLabels();
      saveConfig({ split_compare_pct: 50 });
    });
    on("cfg-split-compare", "change", function () {
      var sp = parseInt(this.value, 10) || 0;
      saveConfig({ split_compare_pct: sp });
    });

    on("btn-refresh", "click", function () {
      pollStatus();
      loadConfig();
      loadBackends();
      if (state.status && state.status.drs && state.status.drs.supported) {
        loadAutoDiag(state.autoDiagKey || "refresh", true);
      }
      if (isDetailsOpen("acc-diag")) loadLogs();
      if (isDetailsOpen("acc-probe")) {
        loadProbeResult();
        loadProfiles();
      }
      showToast("Refreshed");
    });

    on("acc-diag", "toggle", function () {
      if (this.open) {
        loadLogs();
        if (isDetailsOpen("acc-graphs")) drawTelemetryGraphs();
      }
    });
    on("acc-graphs", "toggle", function () {
      if (this.open) drawTelemetryGraphs();
    });
    on("acc-probe", "toggle", function () {
      if (this.open) {
        loadProbeResult();
        loadProfiles();
      }
    });

    on("upscaler-choices", "click", function (e) {
      var btn = closestAttr(e.target, "data-upscaler");
      if (!btn || btn.disabled || !state.config) return;
      var chosen = btn.getAttribute("data-upscaler");
      if (chosen === "dlss") {
        state.uiUpscalerMode = "dlss";
        state.config.upscaler = "custom_ml";
        state.dlssManagerOpen = false;
        var curId = $("cfg-custom-backend") ? $("cfg-custom-backend").value.trim().toLowerCase() : "";
        if (isDlssPresetId(curId)) {
          state.dlssPreset = curId;
        } else {
          var pE = findBackendPack("dlss_e");
          var pK = findBackendPack("dlss_k");
          state.dlssPreset = (!(pE && pE.manifest_valid) && (pK && pK.manifest_valid)) ? "dlss_k" : "dlss_e";
        }
        if ($("cfg-custom-backend")) $("cfg-custom-backend").value = state.dlssPreset;
        if ($("ml-upload-id")) $("ml-upload-id").value = state.dlssPreset;
        setActiveButtons("upscaler-choices", "data-upscaler", "dlss");
        loadBackends();
        updateCustomMlPanel();
        updateDlssUi();
        renderBackendsList();
        setDirty(true);
        return;
      }
      state.uiUpscalerMode = chosen;
      state.config.upscaler = chosen;
      state.dlssManagerOpen = false;
      setActiveButtons("upscaler-choices", "data-upscaler", chosen);
      if (chosen === "custom_ml" || isFsr4SlotMode(chosen)) loadBackends();
      updateCustomMlPanel();
      updateDlssUi();
      setDirty(true);
    });

    on("dlss-preset-choices", "click", function (e) {
      var btn = closestAttr(e.target, "data-dlss-preset");
      if (!btn) return;
      var preset = btn.getAttribute("data-dlss-preset") === "dlss_k" ? "dlss_k" : "dlss_e";
      state.dlssPreset = preset;
      state.uiUpscalerMode = "dlss";
      if (state.config) state.config.upscaler = "custom_ml";
      if ($("cfg-custom-backend")) $("cfg-custom-backend").value = preset;
      if ($("ml-upload-id")) $("ml-upload-id").value = preset;
      setActiveButtons("upscaler-choices", "data-upscaler", "dlss");
      updateDlssUi();
      updateCustomMlPanel();
      renderBackendsList();
      setDirty(true);
    });

    on("btn-dlss-upload-jump", "click", function () { jumpToByoPackManager(state.dlssPreset); });
    on("btn-dlss-manage-packs", "click", function () {
      if (state.dlssManagerOpen) {
        state.dlssManagerOpen = false;
        updateDlssUi();
      } else {
        jumpToByoPackManager(state.dlssPreset);
      }
    });
    on("btn-fsr4-upload-jump", "click", function () {
      var slot = isFsr4SlotMode(state.uiUpscalerMode) ? state.uiUpscalerMode : "fsr4_full";
      jumpToByoPackManager(slot);
    });
    on("btn-fsr4-manage-packs", "click", function () {
      if (state.dlssManagerOpen) {
        state.dlssManagerOpen = false;
        updateDlssUi();
      } else {
        var slot = isFsr4SlotMode(state.uiUpscalerMode) ? state.uiUpscalerMode : "fsr4_full";
        jumpToByoPackManager(slot);
      }
    });

    on("ml-preset-chips", "click", function (e) {
      var btn = closestAttr(e.target, "data-ml-id");
      if (!btn) return;
      var val = btn.getAttribute("data-ml-id") || "";
      var inp = $("cfg-custom-backend");
      if (inp) {
        inp.value = val;
        if (!val) inp.focus();
      }
      var upInp = $("ml-upload-id");
      if (upInp && val) upInp.value = val;
      if (isDlssPresetId(val)) {
        state.dlssPreset = val.toLowerCase();
      } else if (state.uiUpscalerMode === "dlss") {
        state.uiUpscalerMode = "custom_ml";
        state.dlssManagerOpen = false;
        setActiveButtons("upscaler-choices", "data-upscaler", "custom_ml");
      }
      updateCustomMlPanel();
      updateDlssUi();
      renderBackendsList();
      setDirty(true);
    });

    on("cfg-custom-backend", "input", function () {
      var trimmed = this.value.trim();
      var upInp = $("ml-upload-id");
      if (upInp) upInp.value = trimmed;
      if (isDlssPresetId(trimmed)) {
        state.dlssPreset = trimmed.toLowerCase();
      } else if (state.uiUpscalerMode === "dlss") {
        state.uiUpscalerMode = "custom_ml";
        state.dlssManagerOpen = false;
        setActiveButtons("upscaler-choices", "data-upscaler", "custom_ml");
      }
      updateCustomMlPanel();
      updateDlssUi();
      renderBackendsList();
      setDirty(true);
    });

    on("btn-reload-backends", "click", function () {
      loadBackends();
      showToast("Refreshed pack list");
    });

    on("ml-upload-files", "change", function () {
      var files = this.files;
      if (files && files.length) uploadBackendFiles(files);
      this.value = "";
    });

    on("btn-graph-pause", "click", function () {
      state.graphsPaused = !state.graphsPaused;
      this.textContent = state.graphsPaused ? "Resume" : "Pause";
      drawTelemetryGraphs();
    });
    on("btn-graph-clear", "click", function () {
      state.telemetryHistory = [];
      drawTelemetryGraphs();
    });

    var resizeTimer = null;
    window.addEventListener("resize", function () {
      clearTimeout(resizeTimer);
      resizeTimer = setTimeout(function () { drawTelemetryGraphs(); }, 150);
    });

    on("cr-choices", "click", function (e) {
      var btn = closestAttr(e.target, "data-cr");
      if (!btn || btn.disabled) return;
      state.crPick = btn.getAttribute("data-cr");
      renderCrimson(state.status);
    });
    on("btn-quick-1440", "click", function () { postCfx("/api/crimson", "1440"); });
    on("btn-quick-4k", "click", function () { postCfx("/api/crimson", "4k"); });
    on("fan-range", "input", function () {
      state.fanPick = Number(this.value);
      if (state.status && state.status.hw) renderFan(state.status.hw);
      renderPending();
    });
    on("btn-fan-auto", "click", function () { state.fanPick = null; postCfx("/api/fan", "auto"); });
    on("btn-pack-check", "click", function () { postCfx("/api/pack", "check").then(function () { showToast("Folder checked"); }); });
    on("pack-choices", "click", function (e) {
      var btn = closestAttr(e.target, "data-pack");
      if (!btn || btn.disabled) return;
      state.packPick = btn.getAttribute("data-pack");
      renderPacks(state.status);
      renderPending();
    });
    on("pack-file", "change", function () {
      var f = this.files && this.files[0], el = this;
      sendPack(f).then(function () { el.value = ""; });
    });
    on("btn-logs-txt", "click", saveLogs);
    on("btn-rep-view", "click", viewReport);
    on("btn-rep-copy", "click", function () {
      viewReport().then(function (t) {
        if (!t) return;
        if (navigator.clipboard && navigator.clipboard.writeText) navigator.clipboard.writeText(t).then(function () { showToast("Report copied"); });
        else showToast("Select and copy the text from the box", "warn");
      });
    });

    on("fg-choices", "click", function (e) {
      var btn = closestAttr(e.target, "data-fg");
      if (!btn || btn.disabled || !state.config) return;
      state.config.fg_mode = btn.getAttribute("data-fg");
      setActiveButtons("fg-choices", "data-fg", state.config.fg_mode);
      if (state.config.fg_mode === "motion" && state.config.fg_multiplier > 2) {
        state.config.fg_multiplier = 2;
        setActiveButtons("fg-mult-choices", "data-mult", 2);
      }
      if ($("btn-mult-x3")) $("btn-mult-x3").disabled = (state.config.fg_mode === "motion");
      if (state.config.fg_mode === "lsfg4" && state.config.fg_multiplier !== 3) {
        state.config.fg_multiplier = state.config.fg_multiplier || 2;
      }
      updateFgMotionVisibility();
      setDirty(true);
    });

    on("osd-choices", "click", function (e) {
      var btn = closestAttr(e.target, "data-osd");
      if (!btn || !state.config) return;
      if (state.config.cfx_osd) state.osdCorner = state.config.cfx_osd;
      state.config.cfx_osd = btn.getAttribute("data-osd") === "1" ? (state.osdCorner || 1) : 0;
      setDirty(true);
      renderOsd();
    });
    on("osd-corner", "click", function (e) {
      var btn = closestAttr(e.target, "data-corner");
      if (!btn || !state.config) return;
      state.osdCorner = parseInt(btn.getAttribute("data-corner"), 10) || 1;
      if (state.config.cfx_osd) { state.config.cfx_osd = state.osdCorner; setDirty(true); }
      renderOsd();
    });
    on("pm-enable", "change", function () {
      $("pm-controls").classList.toggle("hidden", !$("pm-enable").checked);
      pm.bad = pm.good = 0;
      pm.warning = "";
      $("pm-alert").textContent = "";
    });
    on("cfg-low-latency", "change", function () { this.dataset.edited = "yes"; });
    on("cfg-exposure-bias", "input", function () { if (this.dataset) this.dataset.edited = "yes"; });
    on("cfg-exposure-bias", "change", function () { if (this.dataset) this.dataset.edited = "yes"; });
    on("cfg-hud", "change", updateFgMotionVisibility);
    on("fg-mult-choices", "click", function (e) {
      var btn = closestAttr(e.target, "data-mult");
      if (!btn || btn.disabled || !state.config) return;
      state.config.fg_multiplier = parseInt(btn.getAttribute("data-mult"), 10) || 2;
      setActiveButtons("fg-mult-choices", "data-mult", state.config.fg_multiplier);
      if (!isMotionAllowed() && state.config.fg_mode === "motion") {
        state.config.fg_mode = "fsr3_fg";
        setActiveButtons("fg-choices", "data-fg", "fsr3_fg");
        if ($("btn-mult-x3")) $("btn-mult-x3").disabled = false;
      }
      setDirty(true);
    });

    on("quality-choices", "click", function (e) {
      var btn = closestAttr(e.target, "data-quality");
      if (!btn || btn.disabled || !state.config) return;
      state.config.quality_preset = btn.getAttribute("data-quality");
      var scale = qualityPercent(state.config.quality_preset);
      state.drsFixedMode = scale > 0;
      if (scale) $("cfg-render-scale").value = scale;
      updateSliderLabels();
      setActiveButtons("quality-choices", "data-quality", state.config.quality_preset);
      setDirty(true);
    });

    var sliders = [
      "cfg-drs-min", "cfg-drs-max", "cfg-render-scale",
      "cfg-rcas-sharp", "cfg-split-compare",
      "cfg-exposure-bias", "cfg-reactive-scale", "cfg-mip-bias"
    ];
    for (var s = 0; s < sliders.length; s++) {
      on(sliders[s], "input", (function (sid) {
        return function () {
          if (sid === "cfg-render-scale") state.drsFixedMode = true;
          updateSliderLabels();
          setDirty(true);
        };
      })(sliders[s]));
    }

    var inputs = document.querySelectorAll("input[type=checkbox], input[type=number], input[type=text], select");
    for (var k = 0; k < inputs.length; k++) {
      if (inputs[k].id && inputs[k].id.indexOf("cfg-") === 0) {
        inputs[k].addEventListener("change", function () { setDirty(true); });
      }
    }

    on("btn-apply-cfg", "click", applyAll);
    on("btn-reload-cfg", "click", function () { state.crPick = state.packPick = state.fanPick = null; loadConfig({ revert: true }); });
    on("btn-reset-history", "click", function () { saveConfig({ reset_history: true }); });

    on("btn-reload-profiles", "click", loadProfiles);
    on("btn-prof-save", "click", saveProfile);
    on("btn-prof-clear", "click", function () {
      if ($("prof-title-id")) $("prof-title-id").value = "";
      if ($("prof-content")) $("prof-content").value = "";
    });
    on("profile-file-input", "change", function () {
      var file = this.files && this.files[0];
      if (!file) return;
      var stem = file.name.replace(/\.[^.]+$/, "");
      if (/^[A-Za-z0-9][A-Za-z0-9_-]{0,31}$/.test(stem) && $("prof-title-id")) {
        $("prof-title-id").value = stem;
      }
      var reader = new FileReader();
      reader.onload = function () {
        if ($("prof-content")) $("prof-content").value = String(reader.result || "");
      };
      reader.readAsText(file);
    });

    on("btn-run-probe", "click", triggerProbe);
    on("btn-probe-save-direct", "click", saveProbeProfileDirect);
    on("btn-probe-to-editor", "click", function () {
      openProfileEditor(state.lastTitleId || "PPSA00000", state.lastProbeIni);
      showToast("Copied starter profile to editor");
    });

    on("log-filters", "click", function (e) {
      var btn = closestAttr(e.target, "data-lvl");
      if (!btn) return;
      state.logFilter = btn.getAttribute("data-lvl");
      setActiveButtons("log-filters", "data-lvl", state.logFilter);
      renderLogs();
    });
    on("btn-log-pause", "click", function () {
      state.logPaused = !state.logPaused;
      this.textContent = state.logPaused ? "Resume" : "Pause";
    });
    on("btn-log-copy", "click", function () {
      var txt = $("log-output") ? $("log-output").textContent : "";
      if (navigator.clipboard && navigator.clipboard.writeText) {
        navigator.clipboard.writeText(txt).then(function () { showToast("Logs copied"); });
      } else {
        showToast("Select and copy text from the log box", "warn");
      }
    });
  }

  /* ---------------- Boot ---------------- */
  bindEvents();
  updateConfigActionLocks();
  drawTelemetryGraphs();
  loadConfig();
  loadBackends();
  pollStatus();
  setInterval(function () {
    if (!document.hidden) {
      pollStatus({ periodic: true });
      if (isDetailsOpen("acc-diag") && !state.logPaused) loadLogs();
    }
  }, 1500);
})();
