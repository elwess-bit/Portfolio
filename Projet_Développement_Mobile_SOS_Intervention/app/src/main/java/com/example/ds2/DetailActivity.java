package com.example.ds2;

import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.view.View;
import android.widget.Button;
import android.widget.ImageButton;
import android.widget.ImageView;
import android.widget.TextView;
import android.widget.Toast;

import androidx.activity.EdgeToEdge;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

// activite 2: la fiche d'intervention (profil kamel mte3 lexpert)
public class DetailActivity extends AppCompatActivity {

    // signature mte3 l message devis : lesm w laqab kemlin mte3 li bech tdéposi li heya sisi
    private static final String SIGNATURE = "Sirine Hafsia";

    // les données mte3 lexpert men MainActivity
    private String nom;
    private String specialite;
    private String telephone;
    private String email;
    private double latitude;
    private double longitude;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_detail);

        // nzidou espace mte3 status bar w navigation bar bech l contenu ma yet5abech
        View header = findViewById(R.id.enteteDetail);
        final int headerTopBase = header.getPaddingTop();
        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.detailRoot), (v, insets) -> {
            Insets systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars());
            header.setPadding(header.getPaddingLeft(), headerTopBase + systemBars.top,
                    header.getPaddingRight(), header.getPaddingBottom());
            v.setPadding(0, 0, 0, systemBars.bottom);
            return insets;
        });

        // 1
        Intent recu = getIntent();
        nom = recu.getStringExtra(MainActivity.CLE_NOM);
        specialite = recu.getStringExtra(MainActivity.CLE_SPECIALITE);
        telephone = recu.getStringExtra(MainActivity.CLE_TELEPHONE);
        email = recu.getStringExtra(MainActivity.CLE_EMAIL);
        double tarif = recu.getDoubleExtra(MainActivity.CLE_TARIF, 0);
        latitude = recu.getDoubleExtra(MainActivity.CLE_LATITUDE, 0);
        longitude = recu.getDoubleExtra(MainActivity.CLE_LONGITUDE, 0);
        boolean disponible = recu.getBooleanExtra(MainActivity.CLE_DISPONIBLE, false);
        int icone = recu.getIntExtra(MainActivity.CLE_ICONE, R.drawable.ic_outils);
        int rang = recu.getIntExtra(MainActivity.CLE_RANG, 0);
        int total = recu.getIntExtra(MainActivity.CLE_TOTAL, 0);

        // 2
        ImageView imgIconeDetail = findViewById(R.id.imgIconeDetail);
        TextView txtNomDetail = findViewById(R.id.txtNomDetail);
        TextView txtSpecialiteDetail = findViewById(R.id.txtSpecialiteDetail);
        TextView txtRangDetail = findViewById(R.id.txtRangDetail);
        View viewPastilleDetail = findViewById(R.id.viewPastilleDetail);
        TextView txtDispoDetail = findViewById(R.id.txtDispoDetail);
        TextView txtTarifDetail = findViewById(R.id.txtTarifDetail);
        TextView txtTelephoneDetail = findViewById(R.id.txtTelephoneDetail);
        TextView txtEmailDetail = findViewById(R.id.txtEmailDetail);
        TextView txtGpsDetail = findViewById(R.id.txtGpsDetail);
        ImageButton btnRetour = findViewById(R.id.btnRetour);
        Button btnAppeler = findViewById(R.id.btnAppeler);
        Button btnLocaliser = findViewById(R.id.btnLocaliser);
        Button btnDevis = findViewById(R.id.btnDevis);

        // 3
        imgIconeDetail.setImageResource(icone);
        txtNomDetail.setText(nom);
        txtSpecialiteDetail.setText(specialite);
        // lrang men MainActivity (position + 1) donc ma nzidouch 1 houni
        txtRangDetail.setText("Intervenant n°" + rang + " sur " + total);
        if (disponible) {
            viewPastilleDetail.setBackgroundResource(R.drawable.bg_pastille_verte);
            txtDispoDetail.setText(R.string.disponible);
        } else {
            viewPastilleDetail.setBackgroundResource(R.drawable.bg_pastille_rouge);
            txtDispoDetail.setText(R.string.indisponible);
        }
        txtTarifDetail.setText(formaterTarif(tarif));
        txtTelephoneDetail.setText(telephone);
        txtEmailDetail.setText(email);
        txtGpsDetail.setText(latitude + " , " + longitude);

        // 4  bouton retour
        btnRetour.setOnClickListener(v -> finish());

        // 5 - bouton Appeler : y7el composeur w numero maktoub
        btnAppeler.setOnClickListener(v -> {
            Intent intent = new Intent(Intent.ACTION_DIAL);
            intent.setData(Uri.fromParts("tel", telephone, null));
            ouvrirSecurise(intent);
        });

        // 6 - bouton Localiser : y7el l application mte3 les cartes 3ala les coordonnées mte3 l expert
        btnLocaliser.setOnClickListener(v -> {
            Uri geo = Uri.parse("geo:" + latitude + "," + longitude
                    + "?q=" + latitude + "," + longitude + "(" + Uri.encode(nom) + ")");
            Intent intent = new Intent(Intent.ACTION_VIEW, geo);
            ouvrirSecurise(intent);
        });

        // 7 - bouton Demander un devis : y7el l mail b message deja hadher
        btnDevis.setOnClickListener(v -> {
            String objet = "Demande de devis - " + specialite;
            // l message lazem yetsakker b l esm w l laqab mte3 li ydépose
            String corps = "Bonjour " + nom + ",\n\n"
                    + "Je souhaite obtenir un devis pour une intervention (" + specialite + ").\n"
                    + "Pourriez-vous me contacter dès que possible ?\n\n"
                    + "Merci d'avance.\n\n"
                    + "Cordialement,\n"
                    + SIGNATURE;

            Intent intent = new Intent(Intent.ACTION_SENDTO);
            intent.setData(Uri.parse("mailto:" + email));
            intent.putExtra(Intent.EXTRA_SUBJECT, objet);
            intent.putExtra(Intent.EXTRA_TEXT, corps);
            ouvrirSecurise(intent);
        });
    }

    // tbadel el tarif ll texte, exemple : 45 DT/h
    private String formaterTarif(double tarif) {
        if (tarif == Math.floor(tarif)) {
            return ((long) tarif) + " DT/h";
        }
        return tarif + " DT/h";
    }

    // verification ken fama app
    private void ouvrirSecurise(Intent intent) {
        if (intent.resolveActivity(getPackageManager()) != null) {
            startActivity(intent);
        } else {
            // ma famech app
            Toast.makeText(this,
                    "Impossible de réaliser cette action : aucune application compatible n'est installée.",
                    Toast.LENGTH_LONG).show();
        }
    }
}
