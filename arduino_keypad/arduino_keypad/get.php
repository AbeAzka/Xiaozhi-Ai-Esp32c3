<?php 
require("connection.php");

$response = array();
if($_SERVER['REQUEST_METHOD'] == 'POST'){
    $id = $_POST["no"];
    
    $perintah = "SELECT * FROM tbl_messages WHERE no = '$id'";
    $eksekusi = mysqli_query($konek, $perintah);
    $cek = mysqli_affected_rows($konek);
    
    if($cek >0){
        $response["code"] = 1;
        $response["msg"] = "Data Available";
        $response["data"] = array();
        
        while($ambil = mysqli_fetch_object($eksekusi)){
        $F["no"] = $ambil ->no;
        $F["date"] = $ambil ->date;
        $F["topic"] = $ambil ->topic;
        $F["message"] = $ambil ->message;
        
        array_push($response["data"], $F);
        }
    }
    else{
    $response["code"] = 0;
    $response["msg"] = "Data Not Available";
    }
}else{
    $response["code"] = 0;
    $response["msg"] = "No Post Data";
}

echo json_encode($response);
mysqli_close($konek);

?>