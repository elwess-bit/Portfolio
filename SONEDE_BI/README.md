# 💧 SONEDE BI — Système Décisionnel de Pilotage de la Performance

Projet académique de Business Intelligence de bout en bout pour la **Société Nationale d'Exploitation et de Distribution des Eaux (SONEDE)**. Il couvre l'ensemble de la chaîne décisionnelle : extraction et nettoyage des sources, entrepôt de données multidimensionnel, cube analytique SSAS et tableaux de bord Power BI interactifs pour le pilotage de la performance.

> \\\\\\\*\\\\\\\*Mini-projet (DS1)\\\\\\\*\\\\\\\* – Système Décisionnel  
> Travail de groupe (5 à 10 étudiants) avec évaluation individuelle et collective

\---

## 📱 Aperçu du scénario

```text
 ┌──────────────┐   Extraction    ┌──────────────┐   ETL SSIS   ┌──────────────┐
 │   Sources    │ ──────────────▶ │   Staging    │ ───────────▶ │  SONEDE\\\\\\\_DW   │
 │ Excel / CSV  │                 │  SA\\\\\\\_SONEDE   │              │  (SSMS)      │
 └──────────────┘                 └──────────────┘              └──────┬───────┘
                                                                       │
                                                                       ▼
 ┌──────────────┐   Restitution   ┌──────────────┐   Analyse    ┌──────────────┐
 │   Décideurs  │ ◀────────────── │   Power BI   │ ◀─────────── │  SSAS Cube   │
 │  DG / Régions│                 │  Dashboards  │              │  DAX / MDX   │
 └──────────────┘                 └──────────────┘              └──────────────┘
```

\---

## ✨ Fonctionnalités

### Couche 1 – Sources et intégration (SSIS)

* Collecte des fichiers hétérogènes fournis par `data.gov.tn` et l'`ONAGRI` (Excel, CSV, Web).
* Enrichissement obligatoire par au moins **2 jeux de données complémentaires** (climat, démographie, géographie).
* Documentation exhaustive de chaque source externe : organisme, URL, titre, format, fréquence de mise à jour, attributs, objectif décisionnel.
* Profilage et nettoyage : dictionnaire de données, détection des anomalies (formats de date `DD/MM/YYYY` vs `YYYY-MM-DD`, valeurs nulles, doublons de districts, fautes de frappe dans les gouvernorats).
* Chargement temporaire dans la zone de Staging `SA\\\\\\\_SONEDE`.

### Couche 2 – Entrepôt de données (SSMS)

* Base `SONEDE\\\\\\\_DW` modélisée en **schéma en constellation**.
* **Tables de dimensions :** `Dim\\\\\\\_Temps`, `Dim\\\\\\\_Gouvernorat`, `Dim\\\\\\\_Barrage`, `Dim\\\\\\\_Source\\\\\\\_Eau`, `Dim\\\\\\\_Secteur\\\\\\\_Usage`, `Dim\\\\\\\_Type\\\\\\\_Reseau`, `Dim\\\\\\\_Type\\\\\\\_Incident`.
* **Tables de faits :** `Fact\\\\\\\_Production\\\\\\\_Eau`, `Fact\\\\\\\_Consommation`, `Fact\\\\\\\_Reseau\\\\\\\_Incidents`, `Fact\\\\\\\_Qualite`, `Fact\\\\\\\_Finance`.
* Scripts DDL avec clés primaires substituées (`IDENTITY(1,1)`), clés étrangères avec intégrité référentielle, indexation stratégique et types optimisés (`BIGINT`, `INT`, `DECIMAL(18,3)`, `VARCHAR`).
* Requêtes SQL de réconciliation entre Staging et DW (`COUNT(\\\\\\\*)`, `SUM(Volumes)`).

### Couche 3 – Processus ETL (SSIS)

Flux de contrôle strictement séquencé :

1. **Vidage du Staging** — tâche SQL de purge des tables temporaires `SA\\\\\\\_SONEDE`.
2. **Extraction \& chargement Staging** — Data Flows depuis les fichiers Excel/CSV.
3. **Alimentation des Dimensions** — chargement séquentiel des tables dimensionnelles.
4. **Alimentation des Faits** — résolution des clés substituées via composants `Lookup`.
5. **Master Package** — automatisation et traçabilité de l'exécution.

### Couche 4 – Modélisation analytique (SSAS)

* Projet SQL Server Analysis Services (mode Tabulaire ou MOLAP).
* *Data Source View* sur `SONEDE\\\\\\\_DW`.
* Mesures calculées et KPI DAX/MDX : taux de remplissage des barrages, rendement des réseaux, consommation par abonné, taux de pertes, conformité bactériologique, coût par $m^3$ facturé.
* Hiérarchies temporelles, géographiques et sectorielles.

### Couche 5 – Restitution (Power BI)

Application interactive comprenant au minimum **5 interfaces** :

|Page|Contenu|
|-|-|
|**KPI globaux**|Analyse des KPI par date et par gouvernorat|
|**Ressources hydriques**|Productions par date, gouvernorat et ressource (barrages, nappes, dessalement)|
|**Pilotage \& variabilité saisonnière**|Abonnés, distribution, consommation et facturation par date, gouvernorat et secteur|
|**Rendement des réseaux**|Analyse des fuites et pannes par date et par type|
|**Qualité**|Analyse des analyses bactériologiques par date|

\---

## 🎨 Règle d'alignement stratégique (Matrice KPI)

Chaque indicateur est documenté avec : nom, objectif stratégique associé, définition, formule de calcul, unité, fréquence, source, dimensions d'analyse, valeur cible et interprétation.

|Objectif stratégique|KPI exemple|Formule|Unité|
|-|-|-|:-:|
|**Sécuriser la ressource**|Taux de remplissage des barrages|$\\frac{\\text{Volume stocké}}{\\text{Capacité maximale}} \\times 100$|`%`|
|**Réduire les pertes réseau**|Rendement du réseau|$\\frac{\\text{Volume facturé}}{\\text{Volume produit}} \\times 100$|`%`|
|**Maîtriser la demande**|Consommation par habitant|$\\frac{\\text{Volume facturé}}{\\text{Population desservie}}$|$m^3/\\text{hab}$|
|**Garantir la qualité**|Taux de conformité bactériologique|$\\frac{\\text{Analyses conformes}}{\\text{Analyses totales}} \\times 100$|`%`|
|**Optimiser les coûts**|Coût d'exploitation par $m^3$|$\\frac{\\text{Dépenses d'exploitation}}{\\text{Volume facturé}}$|$\\text{DT}/m^3$|

> Une \\\\\\\*\\\\\\\*matrice de traçabilité stratégique\\\\\\\*\\\\\\\* relie `orientations → objectifs → KPI → sources de données`.

\---

## 🛠️ Technologies et notions du cours utilisées

* **Base de données :** MS SQL Server (SSMS), scripts DDL, indexation, contraintes d'intégrité
* **ETL :** SQL Server Integration Services (SSIS), Data Flows, Lookup, Master Package, gestion d'erreurs
* **Analyse multidimensionnelle :** SQL Server Analysis Services (SSAS), mode Tabulaire/MOLAP, DAX/MDX, hiérarchies
* **Restitution :** Power BI Desktop, visualisations interactives, filtres, storytelling décisionnel
* **Préparation :** Microsoft Excel, profilage et nettoyage de données
* **IDE :** Visual Studio
* **Collaboration Git :** travail en équipe sur branches `feature/` dédiées avant fusion sur `main`

\---

## 📊 Sources de données

### Sources fournies

* **ONAGRI** — Situation des barrages (réserves, capacité, taux de remplissage, apports mensuels 2024–2025).
* **data.gov.tn** — Consommation facturée par secteur, volumes distribués/produits, consommation par usage et région, abonnés par usage (2007–2019), desserte en milliers d'habitants (2010–2023), tarifs et redevances, casses et fuites réparées, analyses bactériologiques.

### Sources complémentaires (minimum 2 obligatoires)

* **Données climatiques (INM / World Bank Climate Data)** — pluviométrie, températures.
* **Données démographiques (INS)** — population par gouvernorat, ménages.
* **Données géographiques (data.gov.tn / OpenStreetMap)** — découpage administratif, coordonnées GPS.

\---

## 👥 Équipe

Nefzi	mouhib

Salah	Omar

Guizani	Youssef

Hassine	Mouchir

bdira filali Jihen

Amiri	Wissem

Bellil	yahya

