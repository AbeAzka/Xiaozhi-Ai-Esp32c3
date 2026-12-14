<?php 
include("connection.php"); 
?>
<?php

// $konek= mysqli_connect("103.127.99.151","azka","misxB@T.ErHPMS/2");
// mysqli_select_db($konek,"keypad_ard");
 
 
$lama = 3; // lama data yang tersimpan di database dan akan otomatis terhapus setelah 7 hari
 
// proses untuk melakukan penghapusan data
 
$query = "DELETE FROM tbl_messages
          WHERE DATEDIFF(CURDATE(), date) > $lama";
$hasil = mysqli_query($konek,$query);
?>