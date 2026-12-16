<?php
    require_once 'connexion.php';
    include 'LogIn.html';
    if($_SERVER['REQUEST_METHOD'] === 'POST') {
        $id = $_POST['id'];
        $email = $_POST['email'];
        $password = $_POST['pass'];
        if(empty($email) && empty($password)) {
            echo "<div id='loginnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block;
            margin-top: -130px; margin-bottom: 50px;''>Veuillez remplir tous les champs</div> <br>";
            exit();
        }
        else {
            if(!preg_match("/^[a-zA-Z0-9]{3,8}$/", $id)) {
                echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block; 
                margin-top: -130px; margin-bottom: 50px;'> Identifiant invalide <br></div>";
            }

            if(!filter_var($email, FILTER_VALIDATE_EMAIL)) {
                echo "<div id='loginnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block;
                margin-top: -130px; margin-bottom: 50px;'> Email invalide <br></div>";
            }

            elseif(strlen($password) < 8) {
                echo "<div id='loginnow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
                display: block; margin-top: -130px; margin-bottom: 50px;'> Le mot de passe doit contenir au moins 8 caractères <br></div>";
            }
            else {
                try {
                    
                    $stmt = $pdo->prepare("SELECT * FROM clients WHERE email = ? AND id = ?");
                    $stmt->execute([$email, $id]);
                    $user = $stmt->fetch();
                    
                    if ($user) {
                        echo "<div id='loginnow' style='color: green; background-color: lightgreen; width: 700px; text-align: center; 
                        display: block; margin-top: -130px; margin-bottom: 50px;'> Connexion réussie ! <br></div>";
                        
                    } else {
                        echo "<div id='loginnow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
                        display: block; margin-top: -130px; margin-bottom: 50px;'> Connectez-vous d'abord <br></div>";
                        
                    }
                } 
                catch (PDOException $e) {
                    echo "<div id='loginnow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
                    display: block; margin-top: -130px; margin-bottom: 50px;'> Erreur de connexion à la base de données <br></div>" . $e->getMessage();
                }
            }
        }   
        
    }
?>