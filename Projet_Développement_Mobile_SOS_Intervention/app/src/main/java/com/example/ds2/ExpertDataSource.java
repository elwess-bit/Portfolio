package com.example.ds2;

import java.util.ArrayList;

public class ExpertDataSource {

    // methode statique traja3 lista mte3 les 12 experts
    public static ArrayList<Expert> getExperts() {
        ArrayList<Expert> listeExperts = new ArrayList<>();

        // kol expert 3andou icone ll specialite mte3ou
        listeExperts.add(new Expert(
                "Sami Ben Ali", "Plombier", 45.0, "21111222", "sami.plombier@mail.tn",
                36.8065, 10.1815, true, R.drawable.ic_plomberie));

        listeExperts.add(new Expert(
                "Karim Trabelsi", "Serrurier", 65.0, "22333444", "karim.serrurier@mail.tn",
                35.8256, 10.6369, false, R.drawable.ic_serrurerie));

        listeExperts.add(new Expert(
                "Amira Gharbi", "Réparateur machine à café", 55.0, "50555666", "amira.cafe@mail.tn",
                36.8625, 10.1956, true, R.drawable.ic_cafe));

        listeExperts.add(new Expert(
                "Walid Jaziri", "Électricien", 40.0, "98777888", "walid.elec@mail.tn",
                35.6781, 10.0963, false, R.drawable.ic_electricite));

        listeExperts.add(new Expert(
                "Nadia Mansour", "Réparateur Telecom", 70.0, "24999000", "nadia.telecom@mail.tn",
                34.7406, 10.7603, false, R.drawable.ic_telecom));

        listeExperts.add(new Expert(
                "Hichem Khelifi", "Climatisation", 60.0, "52123456", "hichem.clim@mail.tn",
                35.7643, 10.8113, true, R.drawable.ic_clim));

        listeExperts.add(new Expert(
                "Youssef Bouazizi", "Menuisier", 35.0, "97654321", "youssef.bois@mail.tn",
                36.4561, 10.7376, true, R.drawable.ic_outils));

        listeExperts.add(new Expert(
                "Fatma Chaabane", "Chauffagiste", 80.0, "29876543", "fatma.chauffage@mail.tn",
                36.8190, 10.1658, false, R.drawable.ic_outils));

        listeExperts.add(new Expert(
                "Mehdi Ayari", "Vitrier", 50.0, "55443322", "mehdi.vitre@mail.tn",
                35.5047, 11.0622, false, R.drawable.ic_outils));

        listeExperts.add(new Expert(
                "Salma Hammami", "Domotique", 75.0, "20112233", "salma.smart@mail.tn",
                36.8491, 10.2683, true, R.drawable.ic_outils));

        listeExperts.add(new Expert(
                "Tarek Mejri", "Peintre", 30.0, "99887766", "tarek.peinture@mail.tn",
                33.8815, 10.0982, true, R.drawable.ic_outils));

        listeExperts.add(new Expert(
                "Ines Dridi", "Réparateur Électroménager", 62.0, "54321987", "ines.electro@mail.tn",
                37.2744, 9.8739, false, R.drawable.ic_outils));

        return listeExperts;
    }
}
