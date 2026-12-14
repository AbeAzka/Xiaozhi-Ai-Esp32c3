<?php 
$host = "103.127.99.151"; 
$username = "azka"; 
$pass = "misxB@T.ErHPMS/2"; 
$db = "keypad_ard"; 
$konek = mysqli_connect($host, $username, $pass) or die ('Koneksi Gagal! '); 
mysqli_select_db($konek, $db); 
?>