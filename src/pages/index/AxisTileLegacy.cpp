// -----------------------------------------------------------------------------------
// Axis tile
#include "../../Common.h"

#if DISPLAY_LEGACY_CONFIG == ON
#include "AxisTileLegacy.h"

#include "../KeyValue.h"
#include "../Pages.common.h"

void sendAxisParams(LegacyAxisSettings* a, int axis);

// create the related webpage tile
bool axisTile(int axis, String &data)
{
  bool success = false;
  char temp[256] = "";
  char temp1[80] = "";

  if (axis <= 1 && status.mountFound != SD_TRUE) return success;
  if (axis == 2 && status.rotatorFound != SD_TRUE) return success;
  if (axis > 4 || (axis >= 3 && !status.focuserPresent[axis - 3])) return success;

  switch (axis) {
    case 0: snprintf(temp1, sizeof(temp1), "Axis%d RA/Azm", 1); break;
    case 1: snprintf(temp1, sizeof(temp1), "Axis%d Dec/Alt", 2); break;
    case 2: snprintf(temp1, sizeof(temp1), "Axis%d Rotator", 3); break;
    case 3: case 4: case 5: case 6: case 7: case 8:
      snprintf(temp1, sizeof(temp1), "Axis%d Focuser%d", axis + 1, axis - 2);
    break;
  }
  snprintf_P(temp, sizeof(temp), html_tile_text_beg, "22em", "12.1em", temp1);
  data.concat(temp);
  data.concat(F("<br /><hr>"));
  if (state.driverStatusStr[axis][0] == '?') strcpy(temp1, L_UNKNOWN); else strcpy(temp1, state.driverStatusStr[axis]);
  snprintf_P(temp, sizeof(temp), html_indexDriverStatus, axis, temp1);
  data.concat(temp);

  data.concat(F("<hr>"));
  www.sendContentAndClear(data);

  #if DRIVE_CONFIGURATION == ON
    if (status.getVersionMajor() >= 4 && status.getVersionMajor() < 10) {
      snprintf_P(temp, sizeof(temp), html_collapsable_beg, L_SETTINGS "...");
      data.concat(temp);

      LegacyAxisSettings a;

      // Axis1 RA/Azm
      if (axis == 0) {
        if (!onStep.command(":GXA1#", temp1)) strcpy(temp1, "0");
        if (decodeAxisSettings(temp1, &a)) {
          snprintf_P(temp, sizeof(temp), html_form_begin, "index.htm");
          data.concat(temp);
          if (validateAxisSettings(1, status.mountType == MT_ALTAZM, a)) {
            dtostrf(a.stepsPerMeasure, 1, 3, temp1);
            convert.stripNumericStr(temp1);
            snprintf_P(temp, sizeof(temp), html_configAxisSpd, temp1, 1, 150, 360000L);
            data.concat(temp);
            www.sendContentAndClear(data);

            #if DRIVE_MAIN_AXES_REVERSE == ON
              snprintf_P(temp, sizeof(temp), html_configAxisReverse, a.reverse == ON ? 1 : 0, 1);
              data.concat(temp);
              www.sendContentAndClear(data);
            #endif

            snprintf_P(temp, sizeof(temp), html_configAxisMin, (int)a.min, 1, -360, 0, "&deg;,");
            data.concat(temp);
            www.sendContentAndClear(data);

            snprintf_P(temp, sizeof(temp), html_configAxisMax, (int)a.max, 1, 0, 360, "&deg;,");
            data.concat(temp);
            www.sendContentAndClear(data);

            sendAxisParams(&a, 1);

            data.concat(F("<br /><button type='submit'>" L_UPLOAD "</button> "));
          }
          snprintf_P(temp, sizeof(temp), html_configAxisRevert, 1);
          data.concat(temp);
          data.concat(FPSTR(html_form_end));
          www.sendContentAndClear(data);
          success = true;
        }
      }

      // Axis2 Dec/Alt
      if (axis == 1) {
        if (!onStep.command(":GXA2#", temp1)) strcpy(temp1, "0");
        if (decodeAxisSettings(temp1, &a)) {
          snprintf_P(temp, sizeof(temp), html_form_begin, "index.htm");
          data.concat(temp);
          if (validateAxisSettings(2, status.mountType == MT_ALTAZM, a)) {

            dtostrf(a.stepsPerMeasure, 1, 3, temp1);
            convert.stripNumericStr(temp1);
            snprintf_P(temp, sizeof(temp), html_configAxisSpd, temp1, 2, 150, 360000L);
            data.concat(temp);
            www.sendContentAndClear(data);

            #if DRIVE_MAIN_AXES_REVERSE == ON
              snprintf_P(temp, sizeof(temp), html_configAxisReverse, a.reverse == ON ? 1 : 0, 2);
              data.concat(temp);
            #endif

            snprintf_P(temp, sizeof(temp), html_configAxisMin, (int)a.min, 2, -90, 0, "&deg;,");
            data.concat(temp);
            www.sendContentAndClear(data);

            snprintf_P(temp, sizeof(temp), html_configAxisMax, (int)a.max, 2, 0, 90, "&deg;,");
            data.concat(temp);
            www.sendContentAndClear(data);

            sendAxisParams(&a, 2);

            data.concat(F("<br /><button type='submit'>" L_UPLOAD "</button> "));
          }
          snprintf_P(temp, sizeof(temp), html_configAxisRevert, 2);
          data.concat(temp);
          data.concat(FPSTR(html_form_end));
          www.sendContentAndClear(data);
          success = true;
        }
      }

      // Axis3 Rotator
      if (axis == 2) {
        if (!onStep.command(":GXA3#", temp1)) strcpy(temp1, "0");
        if (decodeAxisSettings(temp1, &a)) {
          snprintf_P(temp, sizeof(temp), html_form_begin, "index.htm");
          data.concat(temp);
          if (validateAxisSettings(3, status.mountType == MT_ALTAZM, a))
          {
            dtostrf(a.stepsPerMeasure, 1, 3, temp1);
            convert.stripNumericStr(temp1);
            snprintf_P(temp, sizeof(temp), html_configAxisSpd, temp1, 3, 10, 3600L);
            data.concat(temp);
            www.sendContentAndClear(data);

            snprintf_P(temp, sizeof(temp), html_configAxisReverse, a.reverse == ON ? 1 : 0, 3);
            data.concat(temp);
            www.sendContentAndClear(data);

            snprintf_P(temp, sizeof(temp), html_configAxisMin, (int)a.min, 3, -360, 0, "&deg;,");
            data.concat(temp);
            www.sendContentAndClear(data);

            snprintf_P(temp, sizeof(temp), html_configAxisMax, (int)a.max, 3, 0, 360, "&deg;,");
            data.concat(temp);
            www.sendContentAndClear(data);

            sendAxisParams(&a, 3);

            data.concat(F("<br /><button type='submit'>" L_UPLOAD "</button> "));
          }
          snprintf_P(temp, sizeof(temp), html_configAxisRevert, 3);
          data.concat(temp);
          data.concat(FPSTR(html_form_end));
          www.sendContentAndClear(data);
          success = true;
        }
      }

      // Axis4 to Axis9 Focusers
      if (axis >= 3 && axis <= 8) {
        int focuser = axis - 3;
        if (status.focuserPresent[focuser]) {
          char temp2[12] = "";
          snprintf(temp2, sizeof(temp2), ":GXA%d#", focuser + 4);
          if (!onStep.command(temp2, temp1)) strcpy(temp1, "0");
          if (decodeAxisSettings(temp1, &a)) {
            snprintf_P(temp, sizeof(temp), html_form_begin, "index.htm");
            data.concat(temp);
            if (validateAxisSettings(focuser + 4, status.mountType == MT_ALTAZM, a)) {

              dtostrf(a.stepsPerMeasure, 1, 3, temp1);
              convert.stripNumericStr(temp1);
              snprintf_P(temp, sizeof(temp), html_configAxisSpu, temp1, focuser + 4);
              data.concat(temp);
              www.sendContentAndClear(data);

              snprintf_P(temp, sizeof(temp), html_configAxisReverse, a.reverse == ON ? 1 : 0, focuser + 4);
              data.concat(temp);
              www.sendContentAndClear(data);

              snprintf_P(temp, sizeof(temp), html_configAxisMin, (int)a.min, focuser + 4, -500, 500, "mm,");
              data.concat(temp);
              www.sendContentAndClear(data);

              snprintf_P(temp, sizeof(temp), html_configAxisMax, (int)a.max, focuser + 4, -500, 500, "mm,");
              data.concat(temp);
              www.sendContentAndClear(data);

              sendAxisParams(&a, focuser + 4);

              data.concat(F("<br /><button type='submit'>" L_UPLOAD "</button> "));
            }
            snprintf_P(temp, sizeof(temp), html_configAxisRevert, focuser + 4);
            data.concat(temp);
            data.concat(FPSTR(html_form_end));
            www.sendContentAndClear(data);
            success = true;
          }
        }
      }

      if (!success) {
        data.concat(L_ADV_SET_AXIS_NO_EDIT "<br />");
      }
      data.concat(FPSTR(html_collapsable_end));
    }
  #endif
  data.concat(FPSTR(html_tile_end));
  www.sendContentAndClear(data);

  return success;
}

// use Ajax key/value pairs to pass related data to the web client in the background
void axisTileAjax(int axis, String &data)
{
  char temp[80], temp1[80];

  snprintf(temp, sizeof(temp), "dvr_stat%d", axis);
  if (state.driverStatusStr[axis][0] == '?') strcpy(temp1, L_UNKNOWN); else strcpy(temp1, state.driverStatusStr[axis]);
  data.concat(keyValueString(temp, temp1));

  www.sendContentAndClear(data);
}

// pass related data back to OnStep
void axisTileGet()
{
  if (status.getVersionMajor() < 4 || status.getVersionMajor() >= 10) return;
  String v;
  char temp[80] = "";

  #if DRIVE_CONFIGURATION == ON
 
    String ssr = www.arg("revert");
    if (!ssr.equals(EmptyStr)) {
      int axis = ssr.toInt();
      if (axis >= 1 && axis <= 5)
      {
        snprintf(temp, sizeof(temp),":SXA%d,R#",axis);
        onStep.commandBool(temp);
      }
      return;
    }

    String axisStr = "0";
    if (!www.arg("a1spm").equals(EmptyStr)) axisStr = "1"; else
    if (!www.arg("a2spm").equals(EmptyStr)) axisStr = "2"; else
    if (!www.arg("a3spm").equals(EmptyStr)) axisStr = "3"; else
    if (!www.arg("a4spm").equals(EmptyStr)) axisStr = "4"; else
    if (!www.arg("a5spm").equals(EmptyStr)) axisStr = "5";


      // send axis settings to OnStep
      String s1 = www.arg("a" + axisStr + "spm");
      String s2 = www.arg("a" + axisStr + "ustp");
      String s3 = www.arg("a" + axisStr + "I");
      String s4 = www.arg("a" + axisStr + "rev");
      String s5 = www.arg("a" + axisStr + "min");
      String s6 = www.arg("a" + axisStr + "max");

      if (axisStr.toInt() > 0 && axisStr.toInt() < 6) {
        if (s2.equals(EmptyStr)) s2 = "-1";
        if (s3.equals(EmptyStr)) s3 = "-1";
        if (s4.equals(EmptyStr)) s4 = "-1";
        if (s5.equals(EmptyStr)) s5 = "-1";
        if (s6.equals(EmptyStr)) s6 = "-1";
        if (s4.equals("0")) s4 = "-1"; else if (s4.equals("1")) s4 = "-2";

        v = s1 + "," + s2 + "," + s3 + "," + s4 + "," + s5 + "," + s6;
        snprintf(temp, sizeof(temp), ":SXA%d,%s#", (int)axisStr.toInt(), v.c_str());
        onStep.commandBool(temp);


      }

  #endif
}

#if DRIVE_CONFIGURATION == ON
void sendAxisParams(LegacyAxisSettings* a, int axis) {
  char temp[300];
  String data = "";
  #if DRIVE_MAIN_AXES_MICROSTEPS == ON
    if (a->microsteps != OFF) {
      snprintf_P(temp, sizeof(temp), html_configAxisMicroSteps, (int)a->microsteps, axis);
      data.concat(temp);
      www.sendContentAndClear(data);
    }
  #endif
  #if DRIVE_MAIN_AXES_CURRENT == ON
    if (a->currentRun != OFF) {
      snprintf_P(temp, sizeof(temp), html_configAxisCurrentTrak, (int)a->currentRun, axis, 3000);
      data.concat(temp);
      www.sendContentAndClear(data);
    }
  #endif
}
#endif

bool decodeAxisSettings(char* s, LegacyAxisSettings* a) {


  if (strcmp(s,"0") != 0) {
    char *ws=s;
    char *conv_end;
    double f=strtod(ws, &conv_end); if (&s[0] != conv_end) a->stepsPerMeasure = f; else return false;
    ws=strchr(ws,','); if (ws != NULL) {
      ws++; a->microsteps = atol(ws);
      ws=strchr(ws,','); if (ws != NULL) {
        ws++; a->currentRun = atol(ws);
        ws=strchr(ws,','); if (ws != NULL) {
          ws++; a->reverse = atol(ws);
          ws=strchr(ws,','); if (ws != NULL) {
            ws++; a->min = atol(ws);
            ws=strchr(ws,','); if (ws != NULL) {
              ws++; a->max = atol(ws);
              return true;
            }
          }
        }
      }
    }
  }
  return false;
}

bool validateAxisSettings(int axisNum, bool altAz, LegacyAxisSettings a) {
  if (axisNum < 1 || axisNum > 5) return false;

  int   MinLimitL[5]   = {-270,-90,-360,  0,  0};
  int   MinLimitH[5]   = { -90,  0,   0,500,500};
  int   MaxLimitL[5]   = {  90,  0,   0,  0,  0};
  int   MaxLimitH[5]   = { 270, 90, 360,500,500};
  float StepsLimitL[5] = {   150.0,   150.0,    5.0, 0.005, 0.005};
  float StepsLimitH[5] = {122400.0,122400.0, 7200.0,  20.0,  20.0};
  int   IrunLimitH[5]  = { 3000, 3000, 1000, 1000, 1000};
  if (altAz) { MinLimitL[0] = -360; MinLimitH[0] = -180; MaxLimitL[0] = 180; MaxLimitH[0] = 360; }
  axisNum--;
  if (a.stepsPerMeasure < StepsLimitL[axisNum] || a.stepsPerMeasure > StepsLimitH[axisNum]) return false;
  if (a.microsteps != OFF && (a.microsteps < 1 || a.microsteps > 256)) return false;
  if (a.currentRun != OFF && (a.currentRun < 0 || a.currentRun > IrunLimitH[axisNum])) return false;
  if (a.reverse != OFF && a.reverse != ON) return false;
  if (a.min < MinLimitL[axisNum] || a.min > MinLimitH[axisNum]) return false;
  if (a.max < MaxLimitL[axisNum] || a.max > MaxLimitH[axisNum]) return false;
  return true;
}


#endif
