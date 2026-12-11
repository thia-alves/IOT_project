String homePagePart1 = F(R"=====(<!DOCTYPE html>
<html lang="en" > <!-- Needed for Screenreaders !-->
<head>
<!-- UTF-8 character set covers most characters in the world -->
  <meta charset="utf-8">
  <!-- Make page respond to screen size !-->
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
 
<!--Include a Title. Used by Search Engines -->
<title> Temperature Reading WebServer </title>
<style>
   
 
   body {       
	background-color: #101827;
	}

    h1 { color: #4ade80; }
    
	.flex-Container{
        display: flex;
        flex-direction: column;
        background-color: #101827;
        color: white;
        align-items: center;
      }
      .camera {
    width: 100%;
    max-width: 560px;
    height: auto;
}
    h1{
    font: bold;
    font-size: 40px;
    font-family: Arial;
    color: #ce2222;
	text-align: center;
  }
    .page {
    background-color: #1e293b;
    border-radius: 12px;
    padding: 20px;
    margin: 15px auto;
    max-width: 600px;
    }

  th, td {
    font-size: 25px;
    padding: 8px;
    text-align: left

}
</style>
</head>
	<body>


		<div class="flex-Container">
		<h1> Home Security </h1>

        <div class="page">
           
     <h2>Live camera feed</h2>
       <img class="camera" src="http://172.20.10.11:81/stream" alt= "camera video stream" >
		<table>
        <tr>
          <th>Sensor</th>
          <th>Value</th>
        </tr>
        <tr>
          <td>Temperature</td>
          <td> )=====");
String homePagePart2 = F(R"=====( </td>
        </tr>
        <tr>
        <td><iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3616556/charts/1?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=60&title=Temp&type=line&xaxis=Time"></iframe>
        </td>
        </tr>
        <tr>
         <td>Degree Cel </td>
         <td> )=====");
String homePagePart3 = F(R"=====(</td>
        </tr>
      </table>
     </div>
     </div>
	</body>
</html>)=====");

 
 
