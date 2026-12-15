# 🚨 SOS Intervention

Application Android native (Java) dédiée aux interventions d'urgence domestique. Elle permet de consulter un annuaire de 12 intervenants spécialisés, de filtrer ceux qui sont immédiatement disponibles, puis d'ouvrir la fiche détaillée d'un expert pour déclencher des actions rapides (appel, localisation GPS, demande de devis).

> \\\*\\\*Mini-projet (DS 2)\\\*\\\* – Programmation Mobile

\---

## 📱 Aperçu du scénario

```text
 ┌──────────────────┐   Intent explicite   ┌──────────────────┐
 │   MainActivity   │ ───────────────────▶ │  DetailActivity  │
 │  Liste \\\& Filtre  │  données + rang/tot  │ Fiche \\\& Actions  │
 └──────────────────┘                      └────────┬─────────┘
                                                    │
                    ┌───────────────────────────────┼───────────────────────────────┐
                    ▼ (ACTION\\\_DIAL)                 ▼ (ACTION\\\_VIEW)                 ▼ (ACTION\\\_SENDTO)
              \\\[ Téléphone ]                   \\\[ Carte GPS ]                   \\\[ Email / Devis ]
```

\---

## ✨ Fonctionnalités

### Activité 1 – `MainActivity` : l'annuaire et le filtre de disponibilité

* Chargement d'une liste de **12 intervenants** fournie par `ExpertDataSource` et modélisée par la classe `Expert` (9 attributs : nom, spécialité, tarif horaire, téléphone, e-mail, latitude, longitude, disponibilité et icône).
* Commutateur de filtrage (`SwitchCompat`) permettant d'afficher uniquement les intervenants disponibles sans réinstancier l'adaptateur (`notifyDataSetChanged()`).
* Affichage de chaque ligne via `ExpertAdapter` et `item\\\_expert.xml` :

  * icône de spécialité, nom en gras, spécialité et tarif horaire en `DT/h` ;
  * pastille verte si disponible, pastille rouge si indisponible (`pastille\\\_verte.xml` / `pastille\\\_rouge.xml`) ;
  * mise en forme conditionnelle si l'intervenant est **indisponible ET que son tarif horaire dépasse 50 DT** : fond gris clair et tarif barré en rouge (avec réinitialisation propre du style lors du recyclage des vues).
* Clic sur un élément de la liste : lancement de `DetailActivity` via un `Intent` explicite transportant les informations de l'intervenant ainsi que son rang et le nombre total d'éléments affichés.

### Activité 2 – `DetailActivity` : la fiche d'intervention et les actions rapides

* Récupération des extras transmis par `MainActivity` (`getIntent()`) et affichage du profil complet :

  * rang de l'intervenant dans la liste affichée (ex. `Intervenant n°4 sur 12`) ;
  * icône, nom, spécialité, tarif horaire, disponibilité, coordonnées (téléphone, e-mail) et coordonnées GPS.
* Trois boutons d'actions rapides reposant sur des **Intents implicites** :

  * **Appeler** (`Intent.ACTION\\\_DIAL` avec URI `tel:`) ;
  * **Localiser** (`Intent.ACTION\\\_VIEW` avec URI `geo:`) ;
  * **Demander un devis** (`Intent.ACTION\\\_SENDTO` avec URI `mailto:`, objet, corps incluant le nom et la spécialité de l'expert, et signature finale avec le nom et prénom).
* Sécurisation systématique avant `startActivity()` via `resolveActivity(getPackageManager()) != null` avec affichage d'un `Toast` si aucune application compatible n'est disponible, et déclaration des `<queries>` correspondantes dans `AndroidManifest.xml`.

\---

## 🎨 Règle d'affichage conditionnel (`ExpertAdapter`)

|Disponibilité|Tarif horaire|Pastille|Style de la ligne / du tarif|
|-|:-:|:-:|-|
|Disponible|Quelconque|🟢 Verte|Affichage normal|
|Indisponible|`<= 50 DT`|🔴 Rouge|Affichage normal|
|Indisponible|`> 50 DT`|🔴 Rouge|Fond gris clair + tarif barré en rouge|

\---

## 🗂️ Structure du projet

```text
app/src/main/
├── AndroidManifest.xml
├── java/com/example/ds2/
│   ├── Expert.java            # Modèle métier (9 attributs)
│   ├── ExpertDataSource.java  # Source des 12 intervenants
│   ├── ExpertAdapter.java     # Adaptateur personnalisé + règle conditionnelle
│   ├── MainActivity.java      # Activité 1 : liste, filtre et navigation
│   └── DetailActivity.java    # Activité 2 : fiche détaillée et intents implicites
└── res/
    ├── layout/
    │   ├── activity\\\_main.xml  # SwitchCompat + ListView
    │   ├── item\\\_expert.xml    # Layout d'une ligne de la liste
    │   └── activity\\\_detail.xml# Fiche d'intervention et boutons d'action
    ├── drawable/
    │   ├── pastille\\\_verte.xml # Indicateur disponibilité active
    │   └── pastille\\\_rouge.xml # Indicateur indisponibilité
    └── values/
        ├── strings.xml
        └── colors.xml
```

\---

## 🛠️ Technologies et notions du cours utilisées

* **Langage :** Java
* **IDE :** Android Studio
* **Layouts \& composants :** `LinearLayout`, `SwitchCompat`, `ListView`, `ImageView`, `TextView`, `Button`
* **Adaptateur \& recyclage :** `ArrayAdapter<Expert>`, réutilisation de `convertView`, `notifyDataSetChanged()`
* **Navigation \& Intents :** Intent explicite (`putExtra` / `getExtra`), Intents implicites (`ACTION\\\_DIAL`, `ACTION\\\_VIEW`, `ACTION\\\_SENDTO`), `resolveActivity()`, `<queries>` dans `AndroidManifest.xml`
* **Collaboration Git :** travail en équipe sur branches `feature/` dédiées avant fusion sur `main`

\---

## 👥 Équipe

* **Sirine Hafsia**
* **Yassmine Bhar**
* **Wissem Amiri**

\---

