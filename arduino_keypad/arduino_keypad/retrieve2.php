<?php 
require("connection.php");

$topic = isset($_GET['topic']) ? $_GET['topic'] : '';
$timestamp = $_SERVER['REQUEST_TIME'];
$timestampwib = $timestamp + 25200;
$timestampwib1 = date('Y-m-j G:i:s', $timestampwib);

$response = array();

if (!empty($topic)) {
    // Jika ada filter topic
    $query = "SELECT * FROM tbl_messages WHERE topic = '$topic' "; //AND date >= CURRENT_DATE()";
} else {
    // Tanpa filter topic (ambil semua hari ini)
    $query = "SELECT * FROM tbl_messages"; //WHERE date >= CURRENT_DATE()";
}

$result = mysqli_query($konek, $query);
$cek = mysqli_num_rows($result);

if ($cek > 0) {
    $response["code"] = 1;
    $response["msg"] = "Data Available";
    $response["data"] = array();

    while($ambil = mysqli_fetch_object($result)) {
        $F = array();
        $F["no"] = $ambil->no;
        $F["date"] = $ambil->date;
        $F["topic"] = $ambil->topic;
        $F["message"] = $ambil->message;

        array_push($response["data"], $F);
    }
} else {
    $response["code"] = 0;
    $response["msg"] = "Data Not Available";
}

echo json_encode($response);
mysqli_close($konek);
?>
