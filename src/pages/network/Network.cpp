// -----------------------------------------------------------------------------------
// Setup Network
#include "Network.h"
#include <Arduino.h>

#include "../../lib/nv/Nv.h"
#include "../../lib/ethernet/EthernetManager.h"
#include "../../lib/wifi/WifiManager.h"

#include "../Page.h"
#include "../Pages.common.h"

extern int webTimeout;
extern int cmdTimeout;

enum NetworkAction { NETWORK_NORMAL, NETWORK_REBOOT_OTA, NETWORK_OTA_NO_PASSWORD, NETWORK_OTA_SAVE_FAILED };
NetworkAction processNetworkGet();

bool restartRequired = false;
bool loginRequired = true;

#ifdef OTA_PRESENT
  #include "../../lib/tasks/OnTask.h"
  typedef struct OtaSettings {
    char password[64];
    bool enabled;
  } OtaSettings;
#endif

void handleNetwork() {
  char temp[420]  = "";
  char temp1[140] = "";

  SERIAL_ONSTEP.setTimeout(webTimeout);
  onStep.serialRecvFlush();

  // Do not change the requested restart mode while a reboot is already pending.
  if (pageRebootPending() && www.hasArg("otareboot")) {
    pageRebootNotice(true);
    return;
  }

  const NetworkAction action = processNetworkGet();
  if (action == NETWORK_REBOOT_OTA) {
    pageRebootNotice(true);
    return;
  }
  if (action == NETWORK_OTA_NO_PASSWORD || action == NETWORK_OTA_SAVE_FAILED) {
    www.sendHeader("Cache-Control", "no-store");
    if (action == NETWORK_OTA_NO_PASSWORD) {
      www.send(200, "text/html", F("<!DOCTYPE html><html><head><meta charset='utf-8'></head><body><h1>" L_SWS_OTA_NOT_STARTED "</h1><p>" L_SWS_OTA_PASSWORD_REQUIRED "</p><p><a href='/net.htm'>" L_SWS_RETURN_NETWORK "</a></p></body></html>"));
    } else {
      www.send(200, "text/html", F("<!DOCTYPE html><html><head><meta charset='utf-8'></head><body><h1>" L_SWS_OTA_NOT_STARTED "</h1><p>" L_SWS_OTA_SAVE_ERROR "</p><p><a href='/net.htm'>" L_SWS_RETURN_NETWORK "</a></p></body></html>"));
    }
    return;
  }

  www.setContentLength(CONTENT_LENGTH_UNKNOWN);
  www.sendHeader("Cache-Control", "no-cache");
  www.send(200, "text/html", String());

  // send a standard http response header
  String data = FPSTR(html_head_begin);
  data.concat(FPSTR(html_main_css_begin));
  www.sendContentAndClear(data);
  data.concat(FPSTR(html_main_css_core));
  data.concat(FPSTR(html_main_css_control));
  www.sendContentAndClear(data);
  data.concat(FPSTR(html_main_css_end));
  data.concat(FPSTR(html_head_end));
  www.sendContentAndClear(data);

  // show this page
  data.concat(FPSTR(html_body_begin));
  www.sendContentAndClear(data);
  pageHeader(PAGE_NETWORK);
  data.concat(FPSTR(html_onstep_page_begin));

  // OnStep wasn't found, show warning and info.
  if (!status.onStepFound) {
    data.concat(FPSTR(html_bad_comms_message));
    data.concat(FPSTR(html_page_and_body_end));
    www.sendContentAndClear(data);
    www.sendContent("");
    return;
  }

  // page contents
  data.concat(F("<div>"));

  if (restartRequired) {
    restartRequired = false;
    data.concat(FPSTR(html_reboot));
  } else
  if (loginRequired) {
    restartRequired = false;
    data.concat(FPSTR(html_login));
  } else {

    #if OPERATIONAL_MODE == WIFI
      snprintf_P(temp, sizeof(temp), html_tile_text_beg, "33em", "19em", L_NETWORK_STA_TITLE); data.concat(temp);
      snprintf_P(temp, sizeof(temp), htmL_NETWORKSSID1, wifiManager.sta->ssid); data.concat(temp);

      uint8_t macsta[6] = {0,0,0,0,0,0};
      WiFi.macAddress(macsta);
      temp1[0] = 0;
      for (int i = 0; i < 6; i++) {
        char temp2[200];
        snprintf(temp2, sizeof(temp2), "%s%02x:", temp1, macsta[i]);
        sstrcpy(temp1, temp2);
      }
      temp1[strlen(temp1) - 1] = 0;

      snprintf_P(temp, sizeof(temp), htmL_NET_MAC,"sta", temp1); data.concat(temp);
      www.sendContentAndClear(data);
      snprintf_P(temp, sizeof(temp), htmL_NET_IP, "sta", (int)wifiManager.sta->ip[0], "sta", (int)wifiManager.sta->ip[1], "sta", (int)wifiManager.sta->ip[2], "sta", (int)wifiManager.sta->ip[3]); data.concat(temp);
      snprintf_P(temp, sizeof(temp), htmL_NET_GW, "sta", (int)wifiManager.sta->gw[0], "sta", (int)wifiManager.sta->gw[1], "sta", (int)wifiManager.sta->gw[2], "sta", (int)wifiManager.sta->gw[3]); data.concat(temp);
      snprintf_P(temp, sizeof(temp), htmL_NET_SN, "sta", (int)wifiManager.sta->sn[0], "sta", (int)wifiManager.sta->sn[1], "sta", (int)wifiManager.sta->sn[2], "sta", (int)wifiManager.sta->sn[3]); data.concat(temp);

      snprintf_P(temp, sizeof(temp), htmL_NETWORKSSID2, wifiManager.sta->dhcpEnabled ? "checked" : "",wifiManager.settings.stationEnabled ? "checked" : ""); data.concat(temp);
      data.concat(FPSTR(html_tile_end));
      www.sendContentAndClear(data);

      snprintf_P(temp, sizeof(temp), html_tile_text_beg, "33em", "19em", L_NETWORK_AP); data.concat(temp);
      data.concat(FPSTR(htmL_NETWORKSSID3A));
      snprintf_P(temp, sizeof(temp), htmL_NETWORKSSID3B, wifiManager.settings.ap.ssid); data.concat(temp);

      uint8_t macap[6] = {0,0,0,0,0,0};
      WiFi.softAPmacAddress(macap);
      temp1[0] = 0;
      for (int i = 0; i < 6; i++) {
        char temp2[200];
        snprintf(temp2, sizeof(temp2), "%s%02x:", temp1, macap[i]);
        sstrcpy(temp1, temp2);
      }
      temp1[strlen(temp1) - 1] = 0;
      
      snprintf_P(temp, sizeof(temp), htmL_NET_MAC_AP, temp1, wifiManager.settings.ap.channel); data.concat(temp);
      www.sendContentAndClear(data);
      snprintf_P(temp, sizeof(temp), htmL_NET_IP, "ap", (int)wifiManager.settings.ap.ip[0], "ap", (int)wifiManager.settings.ap.ip[1], "ap", (int)wifiManager.settings.ap.ip[2], "ap", (int)wifiManager.settings.ap.ip[3]); data.concat(temp);
      snprintf_P(temp, sizeof(temp), htmL_NET_GW, "ap", (int)wifiManager.settings.ap.gw[0], "ap", (int)wifiManager.settings.ap.gw[1], "ap", (int)wifiManager.settings.ap.gw[2], "ap", (int)wifiManager.settings.ap.gw[3]); data.concat(temp);
      snprintf_P(temp, sizeof(temp), htmL_NET_SN, "ap", (int)wifiManager.settings.ap.sn[0], "ap", (int)wifiManager.settings.ap.sn[1], "ap", (int)wifiManager.settings.ap.sn[2], "ap", (int)wifiManager.settings.ap.sn[3]); data.concat(temp);

      snprintf_P(temp, sizeof(temp), htmL_NETWORKSSID7, wifiManager.settings.accessPointEnabled ? "checked" : ""); data.concat(temp);
      data.concat(FPSTR(html_tile_end));
    #else
      snprintf_P(temp, sizeof(temp), html_tile_text_beg, "33em", "19em", "Ethernet"); data.concat(temp);
      data.concat(FPSTR(htmL_NETWORK_ETH_BEG));

      temp1[0] = 0;
      for (int i = 0; i < 6; i++) {
        char temp2[200];
        snprintf(temp2, sizeof(temp2), "%s%02x:", temp1, ethernetManager.settings.mac[i]);
        sstrcpy(temp1, temp2);
      }
      temp1[strlen(temp1) - 1] = 0;

      snprintf_P(temp, sizeof(temp), htmL_NET_MAC,"eth", temp1); data.concat(temp);
      www.sendContentAndClear(data);

      snprintf_P(temp, sizeof(temp), htmL_NET_IP, "eth", (int)ethernetManager.settings.ip[0], "eth", (int)ethernetManager.settings.ip[1], "eth", (int)ethernetManager.settings.ip[2], "eth", (int)ethernetManager.settings.ip[3]); data.concat(temp);
      snprintf_P(temp, sizeof(temp), htmL_NET_GW, "eth", (int)ethernetManager.settings.gw[0], "eth", (int)ethernetManager.settings.gw[1], "eth", (int)ethernetManager.settings.gw[2], "eth", (int)ethernetManager.settings.gw[3]); data.concat(temp);
      snprintf_P(temp, sizeof(temp), htmL_NET_SN, "eth", (int)ethernetManager.settings.sn[0], "eth", (int)ethernetManager.settings.sn[1], "eth", (int)ethernetManager.settings.sn[2], "eth", (int)ethernetManager.settings.sn[3]); data.concat(temp);
      www.sendContentAndClear(data);

      snprintf_P(temp, sizeof(temp), htmL_NETWORK_ETH_DHCP, ethernetManager.settings.dhcpEnabled ? "checked" : ""); data.concat(temp);

      data.concat(FPSTR(htmL_NETWORK_ETH_END));
      data.concat(FPSTR(html_tile_end));
    #endif
    www.sendContentAndClear(data);

    #ifdef OTA_PRESENT
      OtaSettings otaSettings = {"", false};
      nv().kv().get("OTA_SETTINGS", otaSettings);
      
      snprintf_P(temp, sizeof(temp), html_tile_text_beg, "33em", "10em", L_NETWORK_OTA_TITLE); data.concat(temp);
      #if DISPLAY_RESET_CONTROLS != OFF
        snprintf_P(temp, sizeof(temp), htmL_NETWORKSSID8); data.concat(temp);
      #else
        snprintf_P(temp, sizeof(temp), htmL_NETWORKSSID8, otaSettings.enabled ? "checked" : ""); data.concat(temp);
      #endif
      data.concat(FPSTR(html_tile_end));
      www.sendContentAndClear(data);
    #endif

    snprintf_P(temp, sizeof(temp), html_tile_text_beg, "33em", "10em", L_NETWORK_PERFORMANCE); data.concat(temp);
    snprintf_P(temp, sizeof(temp), htmL_NETWORKSerial, cmdTimeout, webTimeout); data.concat(temp);
    data.concat(FPSTR(html_tile_end));
    www.sendContentAndClear(data);

    data.concat(F("<br class='clear' /><hr>"));
    data.concat(FPSTR(html_logout));
    data.concat(F("<hr>"));
  }

  sstrcpy(temp, "</div></div></body></html>");
  data.concat(temp);

  www.sendContentAndClear(data);
  www.sendContent("");
}

NetworkAction processNetworkGet() {
  String v;
  
  bool updateNV = false;

  // Login --------------------------------------------------------------------

  #if OPERATIONAL_MODE == WIFI
    v = www.arg("login");
    if (!v.equals(EmptyStr)) {
      if (!strcmp(wifiManager.settings.masterPassword, (char*)v.c_str())) loginRequired = false;
    }

    v = www.arg("logout");
    if (!v.equals(EmptyStr)) loginRequired = true;
    if (loginRequired) return NETWORK_NORMAL;

    v = www.arg("webpwd");
    if (!v.equals(EmptyStr)) {
      sstrcpy(wifiManager.settings.masterPassword, (char*)v.c_str());
      updateNV = true;
    }
  #else
    v = www.arg("login");
    if (!v.equals(EmptyStr)) {
      if (!strcmp(ethernetManager.settings.masterPassword, (char*)v.c_str())) loginRequired = false;
    }

    v = www.arg("logout");
    if (!v.equals(EmptyStr)) loginRequired = true;
    if (loginRequired) return NETWORK_NORMAL;

    v = www.arg("webpwd");
    if (!v.equals(EmptyStr)) {
      sstrcpy(ethernetManager.settings.masterPassword, (char*)v.c_str());
      updateNV = true;
    }
  #endif

  // Timeouts -----------------------------------------------------------------
  // Cmd channel timeout
  v = www.arg("ccto");
  if (!v.equals(EmptyStr)) {
    cmdTimeout = v.toInt();
    nv().kv().put("NETWORK_TIMEOUT_CMD", cmdTimeout);
  }

  // Web channel timeout
  v = www.arg("wcto");
  if (!v.equals(EmptyStr)) {
    webTimeout = v.toInt();
    nv().kv().put("NETWORK_TIMEOUT_WEB", webTimeout);
  }

  #if OPERATIONAL_MODE == WIFI
    // --------------------------------------------------------------------------
    // Station MAC
    v = www.arg("stmac");
    if (!v.equals(EmptyStr)) {
      // 5c:cf:7f:0f:ad:85
      // first the length should be 17
      if (v.length() == 17) {
        // seperators all in place
        if (v.charAt(2) == ':' && v.charAt(5) == ':' && v.charAt(8) == ':' && v.charAt(11) == ':' && v.charAt(14) == ':') {
          // digits all in 0..9, A..F and validate
          v.toUpperCase();
          uint8_t mac[6];
          int imac[6];
          imac[0] = hexToInt(v.substring(0, 2)); imac[1] = hexToInt(v.substring(3, 5)); imac[2] = hexToInt(v.substring(6, 8));
          imac[3] = hexToInt(v.substring(9, 11)); imac[4] = hexToInt(v.substring(12, 14)); imac[5] = hexToInt(v.substring(15, 17));
          if (imac[0] >= 0 && imac[1] >= 0 && imac[2] >= 0 && imac[3] >= 0 && imac[4] >= 0 && imac[5] >= 0) {
            mac[0] = imac[0]; mac[1] = imac[1]; mac[2] = imac[2]; mac[3] = imac[3]; mac[4] = imac[4]; mac[5] = imac[5]; 
            WiFi.macAddress(mac); restartRequired = true; 
          }
        }
      }
    }

    // Station SSID
    v = www.arg("stssid");
    if (!v.equals(EmptyStr)) {
      if (strcmp(wifiManager.sta->ssid, (char*)v.c_str()) != 0) restartRequired = true;
      sstrcpy(wifiManager.sta->ssid, (char*)v.c_str());

      // if this section was submitted set the stationEnabled default to false
      wifiManager.sta->dhcpEnabled = false;
      wifiManager.settings.stationEnabled = false;

      // flag, the Station settings changed
      updateNV = true;
      restartRequired = true;
    }

    // Station password
    v = www.arg("stpwd");
    if (!v.equals(EmptyStr)) {
      if (strcmp(wifiManager.staPwd->password, (char*)v.c_str()) != 0) restartRequired = true;
      sstrcpy(wifiManager.staPwd->password, (char*)v.c_str());
    }

    // Station dhcp enabled
    v = www.arg("stadhcp");
    if (!v.equals(EmptyStr)) {
      wifiManager.sta->dhcpEnabled = v.toInt();
    }

    // Station enabled
    v = www.arg("staen");
    if (!v.equals(EmptyStr)) {
      wifiManager.settings.stationEnabled = v.toInt();
    }

    // Station ip
    v = www.arg("staip1"); if (!v.equals(EmptyStr)) wifiManager.sta->ip[0] = v.toInt();
    v = www.arg("staip2"); if (!v.equals(EmptyStr)) wifiManager.sta->ip[1] = v.toInt();
    v = www.arg("staip3"); if (!v.equals(EmptyStr)) wifiManager.sta->ip[2] = v.toInt();
    v = www.arg("staip4"); if (!v.equals(EmptyStr)) wifiManager.sta->ip[3] = v.toInt();

    // Station SubNet
    v = www.arg("stasn1"); if (!v.equals(EmptyStr)) wifiManager.sta->sn[0] = v.toInt();
    v = www.arg("stasn2"); if (!v.equals(EmptyStr)) wifiManager.sta->sn[1] = v.toInt();
    v = www.arg("stasn3"); if (!v.equals(EmptyStr)) wifiManager.sta->sn[2] = v.toInt();
    v = www.arg("stasn4"); if (!v.equals(EmptyStr)) wifiManager.sta->sn[3] = v.toInt();

    // Station Gateway
    v = www.arg("stagw1"); if (!v.equals(EmptyStr)) wifiManager.sta->gw[0] = v.toInt();
    v = www.arg("stagw2"); if (!v.equals(EmptyStr)) wifiManager.sta->gw[1] = v.toInt();
    v = www.arg("stagw3"); if (!v.equals(EmptyStr)) wifiManager.sta->gw[2] = v.toInt();
    v = www.arg("stagw4"); if (!v.equals(EmptyStr)) wifiManager.sta->gw[3] = v.toInt();

    // --------------------------------------------------------------------------
    // Access-Point MAC
    v = www.arg("apmac");
    if (!v.equals(EmptyStr)) {
      // 5c:cf:7f:0f:ad:85
      // first the length should be 17
      if (v.length() == 17) {
        // seperators all in place
        if (v.charAt(2) == ':' && v.charAt(5) == ':' && v.charAt(8) == ':' && v.charAt(11) == ':' && v.charAt(14) == ':') {
          // digits all in 0..9,A..F and validate
          v.toUpperCase();
          uint8_t mac[6];
          int imac[6];
          imac[0] = hexToInt(v.substring(0, 2)); imac[1] = hexToInt(v.substring(3, 5)); imac[2] = hexToInt(v.substring(6, 8));
          imac[3] = hexToInt(v.substring(9, 11)); imac[4] = hexToInt(v.substring(12, 14)); imac[5] = hexToInt(v.substring(15, 17));
          if (imac[0] >= 0 && imac[1] >= 0 && imac[2] >= 0 && imac[3] >= 0 && imac[4] >= 0 && imac[5] >= 0) {
            mac[0] = imac[0]; mac[1] = imac[1]; mac[2] = imac[2]; mac[3] = imac[3]; mac[4] = imac[4]; mac[5] = imac[5];
            WiFi.softAPmacAddress(mac); restartRequired = true; 
          }
        }
      }
    }

    // Access-Point SSID
    v = www.arg("apssid");
    if (!v.equals(EmptyStr)) {
      if (strcmp(wifiManager.settings.ap.ssid, (char*)v.c_str()) != 0) restartRequired = true;
      sstrcpy(wifiManager.settings.ap.ssid, (char*)v.c_str());

      // if this section was submitted set the accessPointEnabled default to false
      wifiManager.settings.accessPointEnabled = false;

      // flag, the AP settings changed
      updateNV = true;
      restartRequired = true;
    }

    // Access-Point password
    v = www.arg("appwd");
    if (!v.equals(EmptyStr)) {
      if (strcmp(wifiManager.settings.ap.pwd, (char*)v.c_str()) != 0) restartRequired = true;
      sstrcpy(wifiManager.settings.ap.pwd, (char*)v.c_str());
    }

    // Access-Point channel
    v = www.arg("apch");
    if (!v.equals(EmptyStr)) {
      if (wifiManager.settings.ap.channel != v.toInt()) restartRequired = true;
      wifiManager.settings.ap.channel = v.toInt();
    }

    // Access-Point enabled
    v = www.arg("apen");
    if (!v.equals(EmptyStr)) {
      wifiManager.settings.accessPointEnabled = v.toInt();
    }

    // Access-Point ip
    v = www.arg("apip1"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.ip[0] = v.toInt();
    v = www.arg("apip2"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.ip[1] = v.toInt();
    v = www.arg("apip3"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.ip[2] = v.toInt();
    v = www.arg("apip4"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.ip[3] = v.toInt();

    // Access-Point SubNet
    v = www.arg("apsn1"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.sn[0] = v.toInt();
    v = www.arg("apsn2"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.sn[1] = v.toInt();
    v = www.arg("apsn3"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.sn[2] = v.toInt();
    v = www.arg("apsn4"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.sn[3] = v.toInt();

    // Access-Point Gateway
    v = www.arg("apgw1"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.gw[0] = v.toInt();
    v = www.arg("apgw2"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.gw[1] = v.toInt();
    v = www.arg("apgw3"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.gw[2] = v.toInt();
    v = www.arg("apgw4"); if (!v.equals(EmptyStr)) wifiManager.settings.ap.gw[3] = v.toInt();

    #ifdef OTA_PRESENT
      bool otaChanged = false;
      bool otaReboot = false;
      OtaSettings otaSettings = {"", false};
      nv().kv().get("OTA_SETTINGS", otaSettings);

      // OTA password
      v = www.arg("otapwd");
      if (!v.equals(EmptyStr)) {
        otaChanged = true;
        sstrcpy(otaSettings.password, (char*)v.c_str());
      }

      // OTA one-shot reboot request
      v = www.arg("otareboot");
      if (!v.equals(EmptyStr)) {
        otaChanged = true;
        otaReboot = true;
        otaSettings.enabled = true;
      } else {
        // OTA form submitted: if otaen is absent, treat as unchecked (forced OFF)
        if (www.hasArg("otapwd") || www.hasArg("otaen")) {
          bool otaEnabledRequested = false;
          if (www.hasArg("otaen")) {
            v = www.arg("otaen");
            otaEnabledRequested = (v.toInt() != 0);
          }

          if (otaSettings.enabled != otaEnabledRequested) {
            otaChanged = true;
            otaSettings.enabled = otaEnabledRequested;
            restartRequired = true;
          }
        }
      }

      if (otaReboot) {
        if (strlen(otaSettings.password) == 0) return NETWORK_OTA_NO_PASSWORD;
        if (nv().kv().put("OTA_SETTINGS", otaSettings) != KvPartition::Status::Ok) return NETWORK_OTA_SAVE_FAILED;
        return NETWORK_REBOOT_OTA;
      }
      if (otaChanged) nv().kv().put("OTA_SETTINGS", otaSettings);
    #endif

    if (updateNV) { wifiManager.writeSettings(); }
  #else
    // Ethernet ip
    v = www.arg("ethip1");
    if (!v.equals(EmptyStr)) {
      ethernetManager.settings.ip[0] = v.toInt();
      ethernetManager.settings.dhcpEnabled = false;
    }
    // Ethernet dhcp enabled
    v = www.arg("ethdhcp"); if (!v.equals(EmptyStr)) ethernetManager.settings.dhcpEnabled = v.toInt();

    v = www.arg("ethip2"); if (!v.equals(EmptyStr)) ethernetManager.settings.ip[1] = v.toInt();
    v = www.arg("ethip3"); if (!v.equals(EmptyStr)) ethernetManager.settings.ip[2] = v.toInt();
    v = www.arg("ethip4"); if (!v.equals(EmptyStr)) ethernetManager.settings.ip[3] = v.toInt();

    // Ethernet SubNet
    v = www.arg("ethsn1"); if (!v.equals(EmptyStr)) ethernetManager.settings.sn[0] = v.toInt();
    v = www.arg("ethsn2"); if (!v.equals(EmptyStr)) ethernetManager.settings.sn[1] = v.toInt();
    v = www.arg("ethsn3"); if (!v.equals(EmptyStr)) ethernetManager.settings.sn[2] = v.toInt();
    v = www.arg("ethsn4"); if (!v.equals(EmptyStr)) ethernetManager.settings.sn[3] = v.toInt();

    // Ethernet Gateway
    v = www.arg("ethgw1"); if (!v.equals(EmptyStr)) ethernetManager.settings.gw[0] = v.toInt();
    v = www.arg("ethgw2"); if (!v.equals(EmptyStr)) ethernetManager.settings.gw[1] = v.toInt();
    v = www.arg("ethgw3"); if (!v.equals(EmptyStr)) ethernetManager.settings.gw[2] = v.toInt();
    v = www.arg("ethgw4"); if (!v.equals(EmptyStr)) ethernetManager.settings.gw[3] = v.toInt();

    if (!v.equals(EmptyStr)) {
      updateNV = true;
      restartRequired = true;
    }

    if (updateNV) {
      ethernetManager.writeSettings();
    }
  #endif
  return NETWORK_NORMAL;
}
