package main;

import polymorphism.Aduuchin;
import polymorphism.Honichin;
import polymorphism.Malchin;
import polymorphism.Uherchin;

public class Base {
    public static void main(String[] args) {
        // Malchin a = new Aduuchin();
        // Malchin h = new Honichin();
        // Malchin u = new Uherchin();

        Malchin[] a = new Malchin[3];

        a[0] = new Aduuchin();
        a[1] = new Honichin();
        a[2] = new Uherchin();

        for (int i = 0; i < 3; i ++) {
            a[i].malaaHariul();
        }

        // a.malaaHariul();
        // h.malaaHariul();
        // u.malaaHariul();
    }
}
