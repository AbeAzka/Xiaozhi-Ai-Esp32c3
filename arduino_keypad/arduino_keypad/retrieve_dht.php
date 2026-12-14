<?php 
require("connection.php");
$timestamp = $_SERVER['REQUEST_TIME'];
$timestampwib = $timestamp+25200;
$timestampwib1 = date('Y-m-j G:i:s', $timestampwib);
$lama = 1;
$perintah = "SELECT * FROM dht WHERE date >= CURRENT_DATE()";
$eksekusi = mysqli_query($konek, $perintah);
$cek = mysqli_affected_rows($konek);

if ($cek > 0){
    $response["code"] = 1;
    $response["msg"] = "Data Available";
    $response["data"] = array();
    
    while($ambil = mysqli_fetch_object($eksekusi)){
        $F["no"] = $ambil ->no;
        $F["date"] = $ambil ->date;
        $F["suhu"] = $ambil ->suhu;
        $F["kelembapan"] = $ambil ->kelembapan;
        
        array_push($response["data"], $F);
    }
}else{
    $response["code"] = 0;
    $response["msg"] = "Data Not Available";
}

echo json_encode($response);
mysqli_close($konek);

?>