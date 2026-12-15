package com.example.ds2;

import android.content.Context;
import android.graphics.Paint;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.ArrayAdapter;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.TextView;

import androidx.annotation.NonNull;
import androidx.annotation.Nullable;
import androidx.core.content.ContextCompat;

import java.util.ArrayList;
import java.util.List;

// l Adapter lazem y'heriti men ArrayAdapter<Expert>
public class ExpertAdapter extends ArrayAdapter<Expert> {

    // constructeur : nab3thou l context w l liste (0 5ater bech nesta3mlou layout mte3na f getView)
    public ExpertAdapter(@NonNull Context context, @NonNull ArrayList<Expert> experts) {
        super(context, 0, experts);
    }

    // nbadlou l contenu mte3 nafs l adapter meghir ma n3mlou new ExpertAdapter()
    public void mettreAJourListe(List<Expert> nouvelleListe) {
        // nwa9fou el notification bech lecran ma yet3awedech yetrsam m3a kol ajout
        setNotifyOnChange(false);
        clear();
        addAll(nouvelleListe);
        // notification wa7da felekher bech ListView yetrsam men jdid
        notifyDataSetChanged();
        setNotifyOnChange(true);
    }

    @NonNull
    @Override
    public View getView(int position, @Nullable View convertView, @NonNull ViewGroup parent) {
        // ken ma famech ligne njmou n3awdou nesta3mlouha, naamlou wa7da jdida men item_expert.xml
        if (convertView == null) {
            convertView = LayoutInflater.from(getContext())
                    .inflate(R.layout.item_expert, parent, false);
        }

        // hedhi bch njibou l expert li fi lposition hedhika
        Expert expert = getItem(position);

        // whedhi bch norbtou les vues mte3 ligne
        LinearLayout itemRootLayout = convertView.findViewById(R.id.itemRootLayout);
        ImageView imgIconeExpert = convertView.findViewById(R.id.imgIconeExpert);
        TextView txtNomExpert = convertView.findViewById(R.id.txtNomExpert);
        TextView txtSpecialiteExpert = convertView.findViewById(R.id.txtSpecialiteExpert);
        TextView txtTarifExpert = convertView.findViewById(R.id.txtTarifExpert);
        View viewPastille = convertView.findViewById(R.id.viewPastille);
        TextView txtDispo = convertView.findViewById(R.id.txtDispo);

        // n3amro les données
        imgIconeExpert.setImageResource(expert.getIconeResId());
        txtNomExpert.setText(expert.getNom());
        txtSpecialiteExpert.setText(expert.getSpecialite());

        // formatage mte3 l tarif, exemple : 45 DT/h
        String tarifTexte = (expert.getTarifHoraire() % 1 == 0)
                ? ((int) expert.getTarifHoraire()) + " DT/h"
                : expert.getTarifHoraire() + " DT/h";
        txtTarifExpert.setText(tarifTexte);

        // pastille khadra ken disponible w 7amra ken indisponible
        if (expert.isEstDisponible()) {
            viewPastille.setBackgroundResource(R.drawable.bg_pastille_verte);
            txtDispo.setText(R.string.disponible);
        } else {
            viewPastille.setBackgroundResource(R.drawable.bg_pastille_rouge);
            txtDispo.setText(R.string.indisponible);
        }

        // la regle : indisponible ET tarif > 50 DT (strictement) => fond gris + tarif a7mer
        if (!expert.isEstDisponible() && expert.getTarifHoraire() > 50.0) {
            itemRootLayout.setBackgroundResource(R.drawable.bg_card_grise);
            txtTarifExpert.setTextColor(ContextCompat.getColor(getContext(), R.color.rouge));
            txtTarifExpert.setPaintFlags(txtTarifExpert.getPaintFlags() | Paint.STRIKE_THRU_TEXT_FLAG);
        } else {
            // rj3t el style normal, 5ater l ListView ta3mel recyclage lel lignes
            itemRootLayout.setBackgroundResource(R.drawable.bg_card);
            txtTarifExpert.setTextColor(ContextCompat.getColor(getContext(), R.color.orange));
            txtTarifExpert.setPaintFlags(txtTarifExpert.getPaintFlags() & (~Paint.STRIKE_THRU_TEXT_FLAG));
        }

        return convertView;
    }
}
