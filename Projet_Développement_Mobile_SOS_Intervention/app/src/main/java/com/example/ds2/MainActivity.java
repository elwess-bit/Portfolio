package com.example.ds2;

import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.ListView;
import android.widget.TextView;

import androidx.activity.EdgeToEdge;
import androidx.appcompat.app.AppCompatActivity;
import androidx.appcompat.widget.SwitchCompat;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

import java.util.ArrayList;
import java.util.List;


public class MainActivity extends AppCompatActivity {

    // les cles mte3 putExtra
    public static final String CLE_NOM = "SH_EXPERT_NOM";
    public static final String CLE_SPECIALITE = "SH_EXPERT_SPECIALITE";
    public static final String CLE_TARIF = "SH_EXPERT_TARIF";
    public static final String CLE_TELEPHONE = "SH_EXPERT_TELEPHONE";
    public static final String CLE_EMAIL = "SH_EXPERT_EMAIL";
    public static final String CLE_LATITUDE = "SH_EXPERT_LATITUDE";
    public static final String CLE_LONGITUDE = "SH_EXPERT_LONGITUDE";
    public static final String CLE_DISPONIBLE = "SH_EXPERT_DISPONIBLE";
    public static final String CLE_ICONE = "SH_EXPERT_ICONE";
    public static final String CLE_RANG = "SH_EXPERT_RANG";
    public static final String CLE_TOTAL = "SH_EXPERT_TOTAL";

    // liste kemla mte3 les experts :tetbadalch
    private List<Expert> tousLesExperts;
    // adapter wa7ed bark, naamlouh 1 seule fois
    private ExpertAdapter adapter;
    private TextView txtCompteur;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_main);

        // nzidou l espace mte3 status bar w navigation bar bech l contenu ma yet5abech
        View header = findViewById(R.id.enteteHeader);
        ListView listViewExperts = findViewById(R.id.listViewExperts);
        final int headerTopBase = header.getPaddingTop();
        final int listeBottomBase = listViewExperts.getPaddingBottom();
        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main), (v, insets) -> {
            Insets systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars());
            header.setPadding(header.getPaddingLeft(), headerTopBase + systemBars.top,
                    header.getPaddingRight(), header.getPaddingBottom());
            listViewExperts.setPadding(listViewExperts.getPaddingLeft(), listViewExperts.getPaddingTop(),
                    listViewExperts.getPaddingRight(), listeBottomBase + systemBars.bottom);
            return insets;
        });

        SwitchCompat switchDisponibles = findViewById(R.id.switchDisponibles);
        txtCompteur = findViewById(R.id.txtCompteur);

        // jbt les 12 experts men ExpertDataSource
        tousLesExperts = ExpertDataSource.getExperts();

        // n3mlou instance wa7da mte3 ExpertAdapter w ma n3awdouhech fel filtre
        adapter = new ExpertAdapter(this, new ArrayList<>(tousLesExperts));
        listViewExperts.setAdapter(adapter);
        mettreAJourCompteur();

        // ki nbadlou l filtre, nbadlou l liste mte3 nafs l adapter
        switchDisponibles.setOnCheckedChangeListener((buttonView, isChecked) -> appliquerFiltre(isChecked));

        // ki nenzlou 3la ligne, n7ellou DetailActivity b Intent explicite
        listViewExperts.setOnItemClickListener((parent, view, position, id) -> {
            // l expert l mekhtar men l liste l dhahra db
            Expert expertSelectionne = adapter.getItem(position);
            if (expertSelectionne == null) {
                return;
            }

            Intent intent = new Intent(MainActivity.this, DetailActivity.class);
            intent.putExtra(CLE_NOM, expertSelectionne.getNom());
            intent.putExtra(CLE_SPECIALITE, expertSelectionne.getSpecialite());
            intent.putExtra(CLE_TARIF, expertSelectionne.getTarifHoraire());
            intent.putExtra(CLE_TELEPHONE, expertSelectionne.getTelephone());
            intent.putExtra(CLE_EMAIL, expertSelectionne.getEmail());
            intent.putExtra(CLE_LATITUDE, expertSelectionne.getLatitude());
            intent.putExtra(CLE_LONGITUDE, expertSelectionne.getLongitude());
            intent.putExtra(CLE_DISPONIBLE, expertSelectionne.isEstDisponible());
            intent.putExtra(CLE_ICONE, expertSelectionne.getIconeResId());

            // rang w total fel liste el dhahra (position tebda men 0 donc nzidou 1)
            intent.putExtra(CLE_RANG, position + 1);
            intent.putExtra(CLE_TOTAL, adapter.getCount());

            startActivity(intent);
        });
    }

    // nfiltriw les experts selon letat mte3 lfiltre meghir ma n3awdou n3mlou l adapter
    private void appliquerFiltre(boolean afficherUniquementDisponibles) {
        List<Expert> resultat = new ArrayList<>();
        for (Expert expert : tousLesExperts) {
            if (!afficherUniquementDisponibles || expert.isEstDisponible()) {
                resultat.add(expert);
            }
        }
        adapter.mettreAJourListe(resultat);
        mettreAJourCompteur();
    }

    // na3mlou affichage lnbre mte3 les experts li dhahrin
    private void mettreAJourCompteur() {
        int n = adapter.getCount();
        txtCompteur.setText(n + (n > 1 ? " experts affichés" : " expert affiché"));
    }
}
