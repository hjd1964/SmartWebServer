// -----------------------------------------------------------------------------------
// The home page, status information
#include "Index.h"

#include "../Page.h"
#include "../Pages.common.h"

void processIndexGet();

#if DISPLAY_DEBUG_LOG == ON
// The normal index refresh carries at most one FIFO entry per request.
// The browser retains the last 20 lines across reloads; the controller owns the FIFO.
static void debugLogTile(String &data) {
  data.concat(F("<div class='b1' style='text-align:left;width:800px;max-width:calc(100% - 44px);height:16.5em;display:flex;flex-direction:column'>"
                "<div>OnStepX Debug Log:</div><hr style='width:100%;box-sizing:border-box'>"
                "<div id='debug_scroll' style='flex:1;min-height:0;overflow:auto;text-align:left'>"
                "<div id='debug_state'>Waiting for controller...</div>"
                "<pre id='debug_log' style='margin:0;white-space:pre;font-family:monospace;font-size:0.9em;line-height:1.25'></pre></div>"
                "<span id='debug_rx' style='display:none'></span>"
                "<div><button type='button' onclick='clearDebugLog()'>Clear</button></div>"
                "<script>(function(){var r=document.getElementById('debug_rx'),"
                "p=document.getElementById('debug_log'),s=document.getElementById('debug_scroll'),key='sws.debugLog',lines=[];"
                "try{var saved=JSON.parse(sessionStorage.getItem(key)||'[]');"
                "if(Array.isArray(saved))lines=saved.filter(function(v){return typeof v==='string';}).slice(-20);}catch(e){}"
                "function show(){p.textContent=lines.join('\\n');"
                "try{sessionStorage.setItem(key,JSON.stringify(lines));}catch(e){}}"
                "window.clearDebugLog=function(){lines=[];show();};show();s.scrollTop=s.scrollHeight;"
                "new MutationObserver(function(){var follow=s.scrollTop+s.clientHeight>=s.scrollHeight-2;"
                "var line=r.textContent.substring(1),m=/^@([0-9A-F]{8}) (.*)$/.exec(line);"
                "if(m){var t=parseInt(m[1],16);line=(t?'['+new Date(t*1000).toISOString().slice(0,19).replace('T',' ')+' UT1] ':'[---- -- -- --:--:-- UT1] ')+m[2];}"
                "lines.push(line);if(lines.length>20)lines.shift();show();"
                "if(follow)s.scrollTop=s.scrollHeight;}).observe(r,{childList:true});})();</script>"));
  data.concat(FPSTR(html_tile_end));
  www.sendContentAndClear(data);
}

static void debugLogTileAjax(String &data) {
  // Unsupported controllers return an unframed error, which consumes the
  // command timeout. Back off after failure but retry to detect an upgrade.
  static bool retryPending = false;
  static unsigned long failedAt = 0;
  const unsigned long retryIntervalMs = 30000UL;
  if (retryPending && (unsigned long)(millis() - failedAt) < retryIntervalMs) {
    data.concat(F("debug_state|Debug FIFO unavailable\n"));
    return;
  }
  char reply[80] = "";
  if (!onStep.command(":GXDL#", reply) || (reply[0] != 'L' && strcmp(reply, "E") != 0)) {
    failedAt = millis();
    retryPending = true;
    data.concat(F("debug_state|Debug FIFO unavailable\n"));
    return;
  }
  retryPending = false;
  data.concat(F("debug_state|\n"));
  if (reply[0] != 'L') return;
  data.concat(F("debug_rx|&#8203;"));
  // The shared Ajax handler assigns innerHTML. Escape controller text first.
  for (const char *p = reply + 1; *p; ++p) {
    if (*p == '&') data.concat(F("&amp;"));
    else if (*p == '<') data.concat(F("&lt;"));
    else if (*p == '>') data.concat(F("&gt;"));
    else data.concat(*p);
  }
  data.concat('\n');
}
#endif

void handleRoot()
{
  char temp[240] = "";

  #if DISPLAY_RESET_CONTROLS != OFF
    if (www.arg("boot").equals("reset")) {
      pageRebootNotice(false);
      return;
    }
  #endif

  state.updateController(true);

  SERIAL_ONSTEP.setTimeout(webTimeout);
  onStep.serialRecvFlush();

  processIndexGet();

  www.setContentLength(CONTENT_LENGTH_UNKNOWN);
  www.sendHeader("Cache-Control", "no-cache");
  www.send(200, "text/html", String());

  String data = FPSTR(html_head_begin);
  data.concat(FPSTR(html_main_css_begin));
  www.sendContentAndClear(data);
  data.concat(FPSTR(html_main_css_core));
  data.concat(FPSTR(html_main_css_control));
  www.sendContentAndClear(data);
  data.concat(FPSTR(html_main_css_buttons));
  data.concat(FPSTR(html_main_css_collapse));
  data.concat(FPSTR(html_main_css_end));
  data.concat(FPSTR(html_head_end));
  www.sendContentAndClear(data);

  // show this page
  data.concat(FPSTR(html_body_begin));
  www.sendContentAndClear(data);
  pageHeader(PAGE_CONTROLLER);
  data.concat(FPSTR(html_onstep_page_begin));

  // OnStep wasn't found, show warning and info.
  if (!status.onStepFound) {
    data.concat(FPSTR(html_bad_comms_message));
    data.concat(FPSTR(html_page_and_body_end));
    www.sendContentAndClear(data);
    www.sendContent("");
    return;
  }

  // scripts
  data.concat(F("<script>var ajaxPage='index.txt';</script>\n"));
  www.sendContentAndClear(data);
  data.concat(FPSTR(html_script_ajax));
  www.sendContentAndClear(data);
  snprintf_P(temp, sizeof(temp), html_script_ajax_get, "index-ajax-get.txt");
  data.concat(temp);
  www.sendContentAndClear(data);

  // page contents
  statusTile(data);

  #if DISPLAY_WEATHER == ON
    ambientTile(data);
  #endif

  int numShown = 0;
  int numAxes = 5;
  if (status.getVersionMajor() >= 10) numAxes = 9;
  for (int axis = 0; axis < numAxes; axis++)
  {
    if (axisTile(axis, data)) numShown++;
  }

  data.concat(F("<br class=\"clear\" />\n"));

  #if DISPLAY_DEBUG_LOG == ON || DISPLAY_SERVO_MONITOR == ON || DISPLAY_STALLGUARD_MONITOR == ON
    data.concat(F("<hr>"));
  #endif

  #if DISPLAY_SERVO_MONITOR == ON
    servoTile(data);
  #endif

  #if DISPLAY_STALLGUARD_MONITOR == ON
    stallGuardTile(data);
  #endif

  #if DISPLAY_DEBUG_LOG == ON
    debugLogTile(data);
  #endif

  #if DISPLAY_DEBUG_LOG == ON || DISPLAY_SERVO_MONITOR == ON || DISPLAY_STALLGUARD_MONITOR == ON
    data.concat(F("<br class=\"clear\" />\n"));
  #endif

  #if DRIVE_CONFIGURATION == ON
    data.concat(F("<hr>"));
    if (numShown == 0) data.concat(F("<br />" L_ADV_SET_NO_EDIT "<br />"));

    snprintf_P(temp, sizeof(temp), html_form_begin, "index.htm");
    data.concat(temp);

    data.concat(F("<br /><button name='advanced' type='submit' "));
    if (numShown == 0) data.concat(F("value='enable'>" L_ADV_ENABLE "</button>")); else data.concat(F("value='disable'>" L_ADV_DISABLE "</button>"));

    data.concat(FPSTR(html_form_end));
    www.sendContentAndClear(data);

    if (numShown > 0) {
      data.concat(FPSTR(html_configAxesNotes));
      if (status.getVersionMajor() < 10) data.concat(FPSTR(html_configAxesNotesOnStep));
    } else
      data.concat(F("<br /><hr>"));
    www.sendContentAndClear(data);
  #endif

  data.concat(FPSTR(html_script_collapsible));

  data.concat(FPSTR(html_page_and_body_end));

  www.sendContentAndClear(data);
  www.sendContent("");
}

void indexAjaxGet()
{
  www.setContentLength(CONTENT_LENGTH_UNKNOWN);
  www.sendHeader("Cache-Control", "no-cache");
  www.send(200, "text/plain", String());

  processIndexGet();

  www.sendContent("");
}

void indexAjax() {
  String data = "";

  www.setContentLength(CONTENT_LENGTH_UNKNOWN);
  www.sendHeader("Cache-Control", "no-cache");
  www.send(200, "text/plain", String());

  if (status.onStepFound)
  {
    #if DISPLAY_WEATHER == ON
      ambientTileAjax(data);
    #endif
    statusTileAjax(data);
    #if DISPLAY_DEBUG_LOG == ON
      debugLogTileAjax(data);
    #endif
    int numAxes = 2;
    if (status.getVersionMajor() >= 10) numAxes = 9;
    for (int axis = 0; axis < numAxes; axis++) axisTileAjax(axis, data);
    #if DISPLAY_SERVO_MONITOR == ON
      servoTileAjax(data);
    #endif
    #if DISPLAY_STALLGUARD_MONITOR == ON
      stallGuardTileAjax(data);
    #endif
  }

  www.sendContentAndClear(data);
  www.sendContent("");

  state.lastControllerPageLoadTime = millis();
}

void processIndexGet()
{
  String ssa = www.arg("advanced");
  if (ssa.equals("enable"))
  {
    onStep.commandBool(":SXAC,0#");
  } else
  if (ssa.equals("disable"))
  {
    onStep.commandBool(":SXAC,1#");
  }

  #if DISPLAY_WEATHER == ON
    ambientTileGet();
  #endif
  statusTileGet();
  axisTileGet();
  #if DISPLAY_SERVO_MONITOR == ON
    servoTileGet();
  #endif
  #if DISPLAY_STALLGUARD_MONITOR == ON
    stallGuardTileGet();
  #endif

  state.lastControllerPageLoadTime = millis();
}
