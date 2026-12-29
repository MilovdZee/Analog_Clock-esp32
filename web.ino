void handleRoot() {
  boolean updateAvailable = newestVersion > CURRENT_FIRMWARE_VERSION;
  String newest = newestVersion == ERROR_VALUE ? String("unknown") : String(newestVersion);

  String rootForm = String(CSS) + "<html>\
  <body>\
    <div class=\"container\">\
      <h1>Settings</h1>\
      <p>Firmware version: " + String(CURRENT_FIRMWARE_VERSION) + "</p>\
      <p>Newest version: " + newest + "</p>\
      <form method=\"POST\" action=\"" + (updateAvailable ? "/update" : "/check") + "\">\
        <input class=\"inline\" type=\"submit\" value=\"" + (updateAvailable ? "Update to version " + newest : String("Check for updates")) + "\">\
      </form>\
      <p>Automatic updates: " + (autoUpdate ? "on" : "off (new versions, including fixes, are not installed by themselves)") + "</p>\
      <form method=\"POST\" action=\"/autoupdate\">\
        <input type=\"hidden\" name=\"enabled\" value=\"" + (autoUpdate ? "0" : "1") + "\">\
        <input class=\"inline\" type=\"submit\" value=\"" + (autoUpdate ? "Turn off" : "Turn on") + "\">\
      </form>\
      <div><a href=\"/wifi\">wifi</a></div>\
    </div>\
  </body>\
</html>";

  server.send(200, "text/html", rootForm);
}

void redirectToRoot() {
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleAutoUpdate() {
  // Ignore requests without a valid value
  String enabled = server.arg("enabled");
  if (enabled == "0" || enabled == "1") {
    autoUpdate = enabled == "1";
    EEPROM.write(AUTO_UPDATE_ADDR, autoUpdate ? AUTO_UPDATE_ON : AUTO_UPDATE_OFF);
    EEPROM.commit();
  }
  redirectToRoot();
}

// Only look for a new version, the homepage then shows the update button
void handleCheck() {
  newestVersion = get_update_version();
  redirectToRoot();
}

void handleUpdate() {
  if (newestVersion <= CURRENT_FIRMWARE_VERSION) {
    redirectToRoot();
    return;
  }

  // The update blocks and then restarts the clock, so answer first and start it from loop()
  updateRequested = true;
  String updateForm = String(CSS) + "<html>\
  <head><meta http-equiv=\"refresh\" content=\"60;url=/\"></head>\
  <body>\
    <div class=\"container\">\
      <h1>Updating</h1>\
      <p>Installing version " + String(newestVersion) + ". The clock restarts when it is done.</p>\
      <p>This page returns to the settings after a minute.</p>\
    </div>\
  </body>\
</html>";

  server.send(200, "text/html", updateForm);
}

void handleWifi() {
  if (server.method() == HTTP_POST) {
    tft.fillScreen(GC9A01A_BLACK);
    for (uint16_t degrees = 0; degrees < 360; degrees += 10) {
      float angle = 2.0 * pi / 360 * degrees;
      int x = clock_center_x + (SCREEN_DIAMETER / 2 - 50) * sin(angle);
      int y = clock_center_y - (SCREEN_DIAMETER / 2 - 50) * cos(angle);
      tft.fillCircle(x, y, 10, GC9A01A_YELLOW);
      delay(50);
    }
    delay(500);

    snprintf(ssid, sizeof(ssid), "%s", server.arg("ssid").c_str());
    snprintf(wifiPassword, sizeof(wifiPassword), "%s", server.arg("password").c_str());

    // Store values in EEProm (an empty password means: keep the current one)
    EEPROM.put(SSID_ADDR, ssid);
    if (String(wifiPassword).length() > 0) EEPROM.put(WIFI_PASSWORD_ADDR, wifiPassword);
    EEPROM.commit();

    delay(500);
    ESP.restart();
  }

  // Read back to check if the value is stored correctly
  EEPROM.get(SSID_ADDR, ssid);

  String wifiForm = String(CSS) + "<html>\
  <body>\
    <div class=\"container\">\
    <h1>WiFi Settings</h1>\
      <form method=\"POST\" action=\"/wifi\">\
        SSID:</br>\
        <input type=\"text\" name=\"ssid\" value=\""
                    + String(ssid) + "\"></br></br>\
        Password:</br>\
        <input type=\"password\" name=\"password\" autocomplete=\"new-password\" placeholder=\"leave empty to keep\">\
        <input type=\"submit\" value=\"Submit\">\
      </form>\
    </div>\
  </body>\
</html>";

  server.send(200, "text/html", wifiForm);
}
