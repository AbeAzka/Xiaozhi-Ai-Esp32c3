const char index_html[] PROGMEM = R"rawliteral(
<html>
    <style>
    input[type=text], input[type=password], select, button{
        width: 100%;
        padding: 12px 20px;
        margin: 8px 0;
        display: inline-block;
        border: 1px solid #ccc;
        border-radius: 4px;
        box-sizing: border-box;
    }
    input[type=submit], button{
        background-color: #4CAF50;
        color: white;
        padding: 14px 20px;
        border: none;
        border-radius: 4px;
        cursor: pointer;
    }
    input[type=submit]:hover, button:hover{
        background-color: #45A049;
    }
    div{
        border-radius: 5px;
        background-color: #f2f2f2;
        padding: 20px;
    }
    </style>
    
    <head>
        <title>Wemos - Setup Wifi</title>
    </head>
    
    <body>
        <h3>Pengaturan Wifi | Wemos</h3>
        <div>
            <form action="/action_page">
                <label for="ssid">SSID</label>
                <select id="ssid" name="ssidNew">
                    <option value="">Memuat jaringan...</option>
                </select>
                
                <label for="password">Password</label>
                <input type="password" id="password" name="passNew" placeholder="Kosongkan jika tidak menggunakan password">
                
                <input type="submit" value="Simpan">
            </form>
            <button onclick="resetWiFi()">Reset WiFi</button>
        </div>

        <script>
            function loadWiFiList() {
                fetch('/wifi_list')
                .then(response => response.json())
                .then(data => {
                    let ssidSelect = document.getElementById("ssid");
                    ssidSelect.innerHTML = "";
                    data.forEach(ssid => {
                        let option = document.createElement("option");
                        option.value = ssid;
                        option.textContent = ssid;
                        ssidSelect.appendChild(option);
                    });
                })
                .catch(error => console.error("Error fetching WiFi list:", error));
            }
            
            function resetWiFi() {
                if (confirm("Apakah Anda yakin ingin mereset WiFi?")) {
                    fetch('/reset_wifi', { method: 'POST' })
                    .then(response => response.text())
                    .then(data => alert(data))
                    .catch(error => console.error("Error resetting WiFi:", error));
                }
            }
            
            window.onload = loadWiFiList;
        </script>

    </body>
</html>
)rawliteral";


const char sukses_html[] PROGMEM = R"rawliteral(
<html>
  <style>
    div{
      position: fixed;
      top: 50%;
      left: 50%;
      transform: translate(-50%, -50%);
      text-align: center;
      font-family: Arial, sans-serif;
    }
  </style>
  <head>
    <title>Berhasil | Wemos</title>
  </head>
  
  <body>
    <div>
      <h1>Pengaturan Berhasil Disimpan!</h1>
      <p>Wemos akan mencoba terhubung ke jaringan WiFi baru.</p>
    </div>
  </body>
</html>
)rawliteral";