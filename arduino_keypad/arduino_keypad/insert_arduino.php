<?php 
include "connection.php";
date_default_timezone_set('Asia/Jakarta');

// Cek apakah parameter GET tersedia
if (isset($_GET['switch']) && isset($_GET['status']) && isset($_GET['device_id'])) {
    $switch = $_GET['switch'];      // Contoh: Switch 1 / Switch 2
    $status = $_GET['status'];      // Contoh: ON / OFF
    $idd = $_GET['device_id'];      // Contoh: ON / OFF

    $timestampwib1 = date("Y-m-d H:i:s"); // Format waktu untuk database
    $time = date("H:i:s | Y-m-d");    // Format waktu untuk pesan

    // Format pesan
    $message = "$switch pada Arduino ($idd) $status pada $time";
    $topic = 'Arduino Control';

    // Simpan ke database
    $sqlSimpan = "INSERT INTO tbl_messages(date, topic, message) 
                  VALUES ('$timestampwib1', '$topic', '$message')";
    
    if (mysqli_query($konek, $sqlSimpan)) {
        echo "Data berhasil disimpan: $message";
    } else {
        echo "Query simpan salah: " . mysqli_error($cnn);
    }
} else {
    echo "Parameter GET tidak lengkap.";
}
?>
