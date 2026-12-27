// SWS standard page
#include <Arduino.h>
#include "Page.h"

#include "Pages.common.h"
#include "../lib/tasks/OnTask.h"

static bool rebootPending = false;
static bool rebootIntoOta = false;
static unsigned long rebootRequestedAt = 0;

bool pageRebootPending() { return rebootPending; }

void pageRebootNotice(bool ota) {
  if (rebootPending) ota = rebootIntoOta;
  String data = F("<!DOCTYPE html><html><head><meta charset='utf-8'>"
                  "<meta name='viewport' content='width=device-width,initial-scale=1'>"
                  "<title>" L_SWS_RESTARTING "</title>"
                  "<style>body{background:#181818;color:#ddd;font:16px sans-serif;"
                  "max-width:42em;margin:3em auto;padding:0 1em;line-height:1.5}"
                  "a{color:#ffb6b6}</style></head><body>"
                  "<h1>" L_SWS_RESTARTING "</h1><hr>");
  if (ota) {
    data.concat(F("<p>" L_SWS_OTA_RESTART_INFO "</p>"
                  "<p>" L_SWS_OTA_CONNECTION_INFO "</p>"
                  "<p><a href='/net.htm'>" L_SWS_RETURN_NETWORK "</a></p>"));
  } else {
    data.concat(F("<p>" L_SWS_RESTART_INFO "</p>"
                  "<p>" L_SWS_RECONNECT_INFO "</p>"
                  "<p>" L_SWS_CLIENT_RECONNECT "</p>"
                  "<p><a href='/index.htm'>" L_SWS_OPEN_CONTROLLER "</a></p>"));
  }
  // Prevent a refresh from repeating a GET reboot request.
  data.concat(F("<script>if(window.history&&history.replaceState)history.replaceState(null,'','"));
  data.concat(ota ? F("/net.htm") : F("/index.htm"));
  data.concat(F("');</script></body></html>"));
  www.sendHeader("Cache-Control", "no-store");
  www.send(200, "text/html", data);

  // The main loop starts this countdown after the HTTP handler can finish.
  if (!rebootPending) {
    rebootPending = true;
    rebootIntoOta = ota;
    rebootRequestedAt = millis();
  }
}

void pageRebootPoll() {
  if (!rebootPending || millis() - rebootRequestedAt < (rebootIntoOta ? 10000UL : 2000UL)) return;
  const bool resetOnStep = !rebootIntoOta || SERIAL_BAUD != SERIAL_BAUD_DEFAULT;
  rebootPending = false;
  if (resetOnStep) {
    #if !defined(RESET_PIN) || RESET_PIN == OFF
      onStep.commandBlind(":ERESET#");
    #else
      digitalWrite(RESET_PIN, RESET_PIN_STATE);
      pinMode(RESET_PIN, OUTPUT);
      delay(250);
      pinMode(RESET_PIN, INPUT);
    #endif
    tasks.yield(1000);
  }
  HAL_RESET();
}

void pageHeader(int selected) {
  char temp[80];
  String data = "";

  data.concat(FPSTR(html_onstep_header_begin));
  
  if (strlen(status.configName) > 0) data.concat(status.configName); else data.concat(F("OnStep"));
  data.concat(FPSTR(html_onstep_header_title));
  data.concat(firmwareVersion.str);
  data.concat(F(" (OnStep"));
  if (status.getVersionStr(temp)) data.concat(temp); else data.concat("?");
  www.sendContentAndClear(data);

  data.concat(FPSTR(html_onstep_header_links));

  data.concat(FPSTR(html_links_idx_begin));
  if (selected == PAGE_CONTROLLER) data.concat(FPSTR(html_links_selected));
  data.concat(FPSTR(html_links_idx_end));

  if (status.mountFound == SD_TRUE) {
    data.concat(FPSTR(html_links_mnt_begin));
    if (selected == PAGE_MOUNT) data.concat(FPSTR(html_links_selected));
    data.concat(FPSTR(html_links_mnt_end));
  }

  if (status.rotatorFound == SD_TRUE) {
    data.concat(FPSTR(html_links_rot_begin));
    if (selected == PAGE_ROTATOR) data.concat(FPSTR(html_links_selected));
    data.concat(FPSTR(html_links_rot_end));
    www.sendContentAndClear(data);
  }

  if (status.focuserFound == SD_TRUE) {
    data.concat(FPSTR(html_links_foc_begin));
    if (selected == PAGE_FOCUSER) data.concat(FPSTR(html_links_selected));
    data.concat(FPSTR(html_links_foc_end));
  }

  if (status.auxiliaryFound == SD_TRUE) {
    data.concat(FPSTR(html_links_aux_begin));
    if (selected == PAGE_AUXILIARY) data.concat(FPSTR(html_links_selected));
    data.concat(FPSTR(html_links_aux_end));
  }

  #if ENCODERS == ON
    if (status.mountFound == SD_TRUE) {
      data.concat(FPSTR(html_links_enc_begin));
      if (selected == PAGE_ENCODERS) data.concat(FPSTR(html_links_selected));
      data.concat(FPSTR(html_links_enc_end));
    }
  #endif

  if (status.onStepFound) {
    data.concat(FPSTR(html_links_net_begin));
    if (selected == PAGE_NETWORK) data.concat(FPSTR(html_links_selected));
    data.concat(FPSTR(html_links_net_end));
  }

  data.concat(FPSTR(html_onstep_header_end));
  www.sendContentAndClear(data);
}
