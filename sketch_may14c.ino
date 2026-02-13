// Définition des pins moteurs
const int IN1 = 6; // avancer côté droit
const int IN4 = 9; // avancer côté gauche
const int IN2 = 5; // reculer côté droit
const int IN3 = 8; // reculer côté gauche

// Définition des pins des capteurs IR
const int capteurGauche = 13;
const int capteurCentre = 12;
const int capteurDroit = 11;

// Variables pour le contrôle
const int vitesseNormale = 250;  // Réduire si la voiture est trop rapide
const int vitesseLente = 90;
const int delaiArret = 300;      // Délai avant arrêt complet après perte de ligne
unsigned long tempsPerteLigne = 0;
bool ligneDetectee = false;

void setup() {
  // Initialisation des pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  pinMode(capteurGauche, INPUT);
  pinMode(capteurCentre, INPUT);
  pinMode(capteurDroit, INPUT);
  
  Serial.begin(9600);
}

void loop() {
  // Lecture des capteurs avec anti-rebond
  int gauche = lireCapteur(capteurGauche);
  int centre = lireCapteur(capteurCentre);
  int droit = lireCapteur(capteurDroit);

  // Affichage des valeurs pour débogage
  debugCapteurs(gauche, centre, droit);

  // Logique améliorée de suivi
  if (centre == LOW || gauche == LOW || droit == LOW) {
    ligneDetectee = true;
    tempsPerteLigne = millis();
    
    if (gauche == LOW && centre == HIGH && droit == HIGH) {
      tournerGauche(vitesseNormale, vitesseLente);
    } 
    else if (droit == LOW && centre == HIGH && gauche == HIGH) {
      tournerDroite(vitesseLente, vitesseNormale);
    } 
    else if (gauche == LOW && centre == LOW) {
      tournerGauche(vitesseNormale, 0);
    } 
    else if (droit == LOW && centre == LOW) {
      tournerDroite(0, vitesseNormale);
    } 
    else {
      avancer(vitesseNormale);
    }
  } 
  else {
    // Aucune ligne détectée
    if (ligneDetectee && (millis() - tempsPerteLigne > delaiArret)) {
      arreter();
      ligneDetectee = false;
    }
  }
}

// Fonctions améliorées avec filtrage
int lireCapteur(int pin) {
  // Filtrage anti-rebond (moyenne sur 3 lectures)
  int somme = 0;
  for (int i = 0; i < 3; i++) {
    somme += digitalRead(pin);
    delay(1);
  }
  return (somme > 1) ? HIGH : LOW;
}

void debugCapteurs(int g, int c, int d) {
  Serial.print("G: ");
  Serial.print(g);
  Serial.print(" | C: ");
  Serial.print(c);
  Serial.print(" | D: ");
  Serial.println(d);
}

void avancer(int vitesse) {
  analogWrite(IN1, vitesse);
  analogWrite(IN4, vitesse);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
}

void tournerGauche(int vitesseDroite, int vitesseGauche) {
  analogWrite(IN1, vitesseDroite);
  analogWrite(IN4, vitesseGauche);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
}

void tournerDroite(int vitesseDroite, int vitesseGauche) {
  analogWrite(IN1, vitesseDroite);
  analogWrite(IN4, vitesseGauche);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
}

void arreter() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN4, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
}
