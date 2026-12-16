<?php
    require_once 'connexion.php';
    include 'SignIn.html';
    if($_SERVER['REQUEST_METHOD'] === 'POST') {
        $id = $_POST['id'];
        $username = $_POST['name'];
        $age = $_POST['age'];
        $phone = $_POST['pnum'];
        $email = $_POST['email'];
        $password = $_POST['pass'];
        $cpass = $_POST['cpass'];
        
        if(empty($username) && empty($phone) && empty($email) && empty($password) && empty($cpass)) {
            echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block; 
            margin-top: -130px; margin-bottom: 50px;'>Veuillez remplir tous les champs</div> <br>";
            die();
        }
        else {
            if(!preg_match("/^[a-zA-Z0-9]{3,8}$/", $id)) {
                echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block; 
                margin-top: -130px; margin-bottom: 50px;'> Identifiant invalide <br></div>";
            }

            elseif(!preg_match("/^[a-zA-Z-' ]*$/", $username)) {
                echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block; 
                margin-top: -130px; margin-bottom: 50px;'> Nom invalide <br></div>";
            }

            elseif(!filter_var($age, FILTER_VALIDATE_INT, ["options" => ["min_range"=>18, "max_range"=>100]])) {
                echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block; 
                margin-top: -130px; margin-bottom: 50px;'> Age invalide <br></div>";
            }

            elseif(!preg_match("/^[0-9]{8}$/", $phone)) {
                echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block; 
                margin-top: -130px; margin-bottom: 50px;'> Numéro de téléphone invalide <br></div>";
            }

            elseif(!filter_var($email, FILTER_VALIDATE_EMAIL)) {
                echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block; 
                margin-top: -130px; margin-bottom: 50px;'> Email invalide <br></div>";
            }

            elseif(strlen($password) < 8) {
                echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
                display: block; margin-top: -130px; margin-bottom: 50px;'> Le mot de passe doit contenir au moins 8 caractères <br></div>";
            }
            
            elseif($password !== $cpass) {
                echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
                display: block; margin-top: -130px; margin-bottom: 50px;'> Les mot de passe ne correspondent pas. Il faut le confirmer<br></div>";
            }
            else {
                try {
                    $check = $pdo->prepare("SELECT id, email FROM clients WHERE id = ? OR email = ?");
                    $check->execute([$id, $email]);
                    if ($check->fetch()) {
                        echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block; 
                        margin-top: -130px; margin-bottom: 50px;'> Cet identifiant ou email est déjà utilisé <br></div>";
                    } else {
                        $stmt = $pdo->prepare("INSERT INTO clients (id, nom, age, phone, email, password) VALUES (?, ?, ?, ?, ?, ?)");
                        $stmt->execute([$id, $username, $age, $phone, $email, $password]);
                        echo "<div id='Signnow' style='color: green; background-color: lightgreen; width: 700px; text-align: center; display: block; 
                        margin-top: -130px; margin-bottom: 50px;'> Utilisateur créé avec succès <br></div>";
                    }
                } catch (PDOException $e) {
                    echo "<div id='Signnow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block; 
                    margin-top: -130px; margin-bottom: 50px;'> Erreur lors de la création de l'utilisateur <br></div>" . $e->getMessage();
                }
            }
        }
    }
        
        
    
?>