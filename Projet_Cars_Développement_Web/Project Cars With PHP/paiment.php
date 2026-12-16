<?php
    require_once 'connexion.php';
    include 'paiment.html';
    if($_SERVER['REQUEST_METHOD'] === 'POST') {
        
        $brand = $_POST['brand'];
        $model = $_POST['model'];
        $year = $_POST['year'];
        $price = $_POST['price'];
        $num = $_POST['num'];
        $name = $_POST['name'];
        $id = $_POST['id'];
        $email = $_POST['email'];
        $phone = $_POST['phone'];
        $expires = $_POST['expires'];
        $security = $_POST['security'];


        if(empty($brand) && empty($model) && empty($year) && empty($price) && empty($num) && empty($name) && empty($email) && empty($expires) && empty($security)) {
            echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
            display: block; margin-top: -130px; margin-bottom: 50px;'> Veuillez remplir tous les champs </div> <br>";
            die();
        }
        else {

            if(empty($brand)) {
                echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
                display: block; margin-top: -130px; margin-bottom: 50px;'> Veuillez entrer la marque de la voiture <br></div>";
            }

            elseif(preg_match("/^[a-zA-Z0-9-' ]*$/", $model) === 0) {
                echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
                display: block; margin-top: -130px; margin-bottom: 50px;'> Le modèle de la voiture est invalide <br></div>";
            }

            elseif(preg_match("/^[0-9]{4}$/", $year) === 0) {
                echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
                display: block; margin-top: -130px; margin-bottom: 50px;'> l'année de modèle est invalide <br></div>";
            }

            elseif(!preg_match("/^[0-9]{1,10}$/", $price)) {
                echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
                display: block; margin-top: -130px; margin-bottom: 50px;'> Prix invalide <br></div>";
            }

            elseif(!preg_match("/^[0-9]{16}$/", $num)) {
                echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; 
                display: block; margin-top: -130px; margin-bottom: 50px;'> Numéro de carte invalide <br></div>";
            }

            elseif(preg_match("/^[a-zA-Z-' ]*$/", $name) === 0) {
                echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block;
                margin-top: -130px; margin-bottom: 50px;'> Nom invalide <br></div>";
            }

            elseif(!filter_var($email, FILTER_VALIDATE_EMAIL)) {
                echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block;
                margin-top: -130px; margin-bottom: 50px;'> Email invalide <br></div>";
                
            }

            elseif(!preg_match("/^[0-9]{8}$/", $phone)) {
                echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block;
                margin-top: -130px; margin-bottom: 50px;'> Numéro de téléphone invalide <br></div>";
            }

            elseif(!preg_match("/^(0[1-9]|1[0-2])\/?([0-9]{4})$/", $expires)) {
                echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block;
                margin-top: -130px; margin-bottom: 50px;'> Date d'expiration invalide <br></div>";
            }

            elseif(!preg_match("/^[0-9]{3}$/", $security)) {
                echo "<div id='paynow' style='color: red; background-color: yellow; width: 700px; text-align: center; display: block;
                margin-top: -130px; margin-bottom: 50px;'> Code de sécurité invalide <br></div>";
            }

            else {
                try {
                    
                    $sql = "INSERT INTO achats (id,email,marque, modele, annee, prix) 
                            VALUES (:id, :email, :marque, :modele, :annee, :prix)";

                    $stmt = $pdo->prepare($sql);
                    $stmt->bindParam(':id', $id);
                    $stmt->bindParam(':email', $email);
                    $stmt->bindParam(':marque', $brand);
                    $stmt->bindParam(':modele', $model);
                    $stmt->bindParam(':annee', $year);
                    $stmt->bindParam(':prix', $price);
                    $stmt->execute();

                    echo "<div id='paynow' style='color: green; background-color: lightgreen; width: 700px; text-align: center; display: block;
                    margin-top: -130px; margin-bottom: 50px;'> Paiement effectué avec succès <br></div>";

                } catch (PDOException $e) {
                    echo "Erreur lors de l'insertion : " . $e->getMessage();
                }
                
            }
        }
    }
?>