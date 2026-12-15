# ⏳ Douane Temporelle (Time Travel Customs)

Application Android native (Java) qui simule un **poste de douane pour voyageurs du temps**.
Un agent enregistre un voyageur, inspecte son profil comme sur un passeport, puis rend un verdict : **saut temporel approuvé** ou **refusé (risque de paradoxe)**.

> Mini-projet (DS 1) – Programmation Mobile – 3ème BI, FSEGT
> Enseignant : Nidhal Jelassi

\---

## 📱 Aperçu du scénario

```
 ┌──────────────────┐   Intent explicite   ┌───────────────────────┐   Intent explicite   ┌──────────────────┐
 │   MainActivity   │ ───────────────────▶ │  VerificationActivity │ ───────────────────▶ │  ResultActivity  │
 │   Formulaire     │  nom, années, motif  │  Scanner de paradoxe  │  verdict + nom       │  Verdict final   │
 └──────────────────┘                      └───────────────────────┘                      └──────────────────┘
          ▲                                                                                        │
          └──────────────── bouton « Nouveau voyageur » (fermeture des activités) ────────────────┘
```

\---

## ✨ Fonctionnalités

### Activité 1 – `MainActivity` : le formulaire d'enregistrement

* Saisie du **nom** du voyageur.
* Saisie de l'**année de naissance** (ex. 1990) et de l'**année de destination** (ex. 2050), en clavier numérique limité à 4 chiffres.
* Choix du **motif du voyage** dans une liste déroulante (`Spinner`) : *Tourisme*, *Modification du passé*, *Fuite*.
* Bouton **« Inspecter le profil »** :

  * vérifie que les champs ne sont pas vides (message d'erreur sur le champ concerné) ;
  * vérifie que l'année de destination n'est pas antérieure à l'année de naissance ;
  * lance `VerificationActivity` avec un **Intent explicite** et transmet les données avec `putExtra`.

### Activité 2 – `VerificationActivity` : le scanner de paradoxe

* Récupère les données de l'activité 1 et affiche un résumé en style « passeport » :

  * **Nom** du voyageur ;
  * **Âge temporel** = année de destination − année de naissance ;
  * **Motif** du voyage.
* Deux boutons :

  * **« Approuver le saut temporel »** → verdict `true` ;
  * **« Refuser (Risque de paradoxe) »** → verdict `false`.
* **Règle métier** : si le motif est *Modification du passé* **et** que l'âge temporel est un **nombre premier**, le bouton « Approuver » est **désactivé dès le chargement** de l'activité.
* Chaque bouton lance `ResultActivity` avec un Intent explicite qui transporte le **verdict (booléen)** et le **nom du voyageur**.

### Activité 3 – `ResultActivity` : le verdict

* Écran simple dont le **fond change selon le verdict** : vert si approuvé, rouge si refusé.
* Message personnalisé :

  * approuvé → « Bon voyage *\[Nom]* » ;
  * refusé → « *\[Nom]* est en état d'arrestation temporelle ».
* Bouton **« Nouveau voyageur »** : retourne à `MainActivity` en fermant les activités précédentes.

\---

## 🧪 Exemples de règle métier

|Naissance|Destination|Motif|Âge temporel|Premier ?|Bouton « Approuver »|
|-|-|-|-|-|-|
|1990|2050|Modification du passé|60|non|✅ actif|
|1990|2003|Modification du passé|13|oui|❌ désactivé|
|1990|2003|Tourisme|13|oui|✅ actif (le motif n'est pas concerné)|
|2000|2007|Modification du passé|7|oui|❌ désactivé|

\---

## 🗂️ Structure du projet

```
app/src/main/
├── AndroidManifest.xml
├── java/com/example/douanetemporelle/
│   ├── MainActivity.java          # Activité 1 : formulaire d'enregistrement
│   ├── VerificationActivity.java  # Activité 2 : scanner de paradoxe
│   ├── ResultActivity.java        # Activité 3 : verdict
│   └── Cles.java                  # Matricule + construction statique des clés des extras
└── res/
    ├── layout/
    │   ├── activity\\\\\\\_main.xml          # LinearLayout vertical dans un ScrollView
    │   ├── activity\\\\\\\_verification.xml  # LinearLayout horizontal (0.3 image / 0.7 RelativeLayout)
    │   └── activity\\\\\\\_result.xml        # Écran du verdict
    ├── values/
    │   └── strings.xml                # Textes + tableau des motifs (string-array)
    └── drawable/ mipmap/              # Image du passeport, icônes
```

\---

## 🛠️ Technologies et notions du cours utilisées

* **Langage** : Java
* **IDE** : Android Studio
* **Layouts** : `LinearLayout`, `RelativeLayout`, `ScrollView`, `layout\\\\\\\_weight`
* **Composants** : `EditText`, `Spinner` (alimenté par un `string-array`), `Button`, `TextView`, `ImageView`
* **Navigation** : Intents explicites, `putExtra` / `getExtra`
* **Autres** : `Toast`, `setError`, `finish()` / flags d'Intent pour fermer les activités précédentes

\---

\---

## 👥 Équipe

* Razan Salem
* Amiri Wissem
* Sarah Ayari

\---

\---

## 📄 Contexte académique

Projet réalisé dans le cadre du cours de **Programmation Mobile** (3ème BI – FSEGT), mini-projet DS 1 : « Douane Temporelle ». Les fonctionnalités non demandées dans l'énoncé étaient libres ; elles peuvent être listées ci-dessous.

