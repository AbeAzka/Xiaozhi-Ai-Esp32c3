<?php
        include "gulung.php";
        $timestamp = $_SERVER['REQUEST_TIME'];
		$timestampwib = $timestamp+25200;
		$timestampwib1 = date('Y-m-j G:i:s', $timestampwib);
		//$timestampwib1 = date('G:i A , d F Y' , $timestampwib);
		
		@$nama = isset($_GET['nama'])?$_GET['nama']:null;
		@$status = isset($_GET['status'])?$_GET['status']:null;
// 		@$token = isset($_GET['token'])?$_GET['token']:null;
		//@$value2 = isset($_GET['value2'])?$_GET['value2']:null;
	if ($nama != "") {
	    include "connection.php";
	    if ($status != "") {
	    $i = 0;
        $no = $i++;
	    $message = 'Pintu brankas punya '.$nama. ' '.$status.'';
	    $topic = 'brankas1';
	    $sqlSimpan = "INSERT INTO tbl_messages(no ,date, topic, message) VALUES ('$no','$timestampwib1','$topic','$message')";
		mysqli_query($konek, $sqlSimpan) or die ("Query simpan salah : ".mysqli_error());
	    }
	    else{
	        echo"";
	    }
	    /*
		//include "koneksiinput.php";
		//$tandon_awal=mysqli_fetch_array(mysqli_query($konek, "SELECT tandon AS tandon_awal FROM $type ORDER BY no DESC LIMIT 1"));
		//var_dump($tandon_awal);
		//echo "halo0  $tandon_awal[0]";
	    //echo "halo1  $tandon_awal[1]";
		//echo "sekarang  $value1";
		//$temptandon_awal=mysqli_fetch_array(mysqli_query($konek, "SELECT temptandon AS temptandon_awal FROM $type ORDER BY no DESC LIMIT 1"));
		
		//$timestamp = $_SERVER['REQUEST_TIME'];
		//$timestampwib = $timestamp+25200;
		//$timestampwib1 = date('Y-m-j G:i:s', $timestampwib);
		if ($status != "") {
		//$sqlSimpan = "INSERT INTO $type(date, tandon, temptandon) VALUES ('$timestampwib1','$value1','$tandon_awal[0]')";
		//mysqli_query($konek, $sqlSimpan) or die ("Query simpan salah : ".mysqli_error());
		    if($nama == "Semua"){
		        $target = "6281931845180,6287878338703,6287784447150";
				//echo "halo";
				$curl = curl_init();
				$msg="*BRANKAS!*";

				curl_setopt_array($curl, array(
				  CURLOPT_URL => 'https://api.fonnte.com/send',
				  CURLOPT_RETURNTRANSFER => true,
				  CURLOPT_ENCODING => '',
				  CURLOPT_MAXREDIRS => 10,
				  CURLOPT_TIMEOUT => 0,
				  CURLOPT_FOLLOWLOCATION => true,
				  CURLOPT_HTTP_VERSION => CURL_HTTP_VERSION_1_1,
				  CURLOPT_CUSTOMREQUEST => 'POST',
				  CURLOPT_POSTFIELDS => array(
				'target' => $target,
// 				'message' => $msg.' '.$nama. ' pintu brankas ' .$status. '
				
// Waktu Terbuka: ' . $timestampwib1 . '', 
                'message' => $msg.' '.$nama. ' pintu brankas ' .$status. '',
				//'message' => $msg, 

				),
				  CURLOPT_HTTPHEADER => array(
					'Authorization: QbpUcMWIMy-5_RnzCzfv'
				  ),
				));

				$response = curl_exec($curl);

				curl_close($curl);
		    }else{
				$target = "6287878338703, 6287784447150";
				//echo "halo";
				$curl = curl_init();
                $msg="*BRANKAS!*";
				curl_setopt_array($curl, array(
				  CURLOPT_URL => 'https://api.fonnte.com/send',
				  CURLOPT_RETURNTRANSFER => true,
				  CURLOPT_ENCODING => '',
				  CURLOPT_MAXREDIRS => 10,
				  CURLOPT_TIMEOUT => 0,
				  CURLOPT_FOLLOWLOCATION => true,
				  CURLOPT_HTTP_VERSION => CURL_HTTP_VERSION_1_1,
				  CURLOPT_CUSTOMREQUEST => 'POST',
				  CURLOPT_POSTFIELDS => array(
				'target' => $target,
// 				'message' => $msg.' Pintu brankas punya '.$nama. ' ' .$status. '
				
// Waktu Terbuka: ' . $timestampwib1 . '', 
                'message' => $msg.' Pintu brankas punya '.$nama. ' ' .$status. '', 
				

				),
				  CURLOPT_HTTPHEADER => array(
					'Authorization: QbpUcMWIMy-5_RnzCzfv'
				  ),
				));

				$response = curl_exec($curl);

				curl_close($curl);
				//echo $response; 
				
				
				*/
		
		
		//else {
			//tidak memasukkan nilai flowrate ke database jika nilainya 0.00 L
		//}
	} else {
		echo "Its works!";
	}
	
	
	
	
// if($token != ""){
//     sendFCM();
// }else{
//     echo "It works!";
// }




