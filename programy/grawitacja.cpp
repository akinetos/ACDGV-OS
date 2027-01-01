class Gravity:public program {
    public:
      int x = 64;
      int y = 128;

      int maxX = 127;
      int maxY = 255;

      int bounceX = 0;
      int bounceY = 0;

      int port = -1;
      int promien = 15;
      int previousPort = -1;

      int gestureTimestamp = 0;
      String gestureDirection = "";
      String version = "8";

      int indeksCzujnikaNachylenia = -1;

      void aktualizuj() {
        if (this->active) {
          int precyzja = 40;
          int tiltX = 0;
          int tiltY = 0;

          if (this->indeksCzujnikaNachylenia > -1) {
            tiltX -= (int)(i2c.czujniki[this->indeksCzujnikaNachylenia]->czytajLiczbe("x") * precyzja);
            tiltY += (int)(i2c.czujniki[this->indeksCzujnikaNachylenia]->czytajLiczbe("y") * precyzja);
          }
          
          /*
          if (gd.changed || ((this->gestureTimestamp + 1000) > millis())) {
            if (gd.changed) {
              this->gestureTimestamp = millis();
              this->gestureDirection = gd.gesture;
            }
            
            if (this->gestureDirection == "gora") tiltY -= 1;
            if (this->gestureDirection == "dol") tiltY += 1;
            if (this->gestureDirection == "lewo") tiltX -= 1;
            if (this->gestureDirection == "prawo") tiltX += 1;
          }
          */

          if (this->bounceX < -0.01 || this->bounceX > 0.01) {
            this->x += this->bounceX;
            this->bounceX *= 0.99;
          } else {
            this->x += tiltX;
          }

          if (this->bounceY < -0.01 || this->bounceY > 0.01) {
            this->y += this->bounceY;
            this->bounceY *= 0.99;
          } else {
            this->y += tiltY;
          }

          if (this->x - this->promien < 0 || this->x + this->promien > this->maxX) {
            if (this->x < 0) this->x = 0;
            if (this->x > this->maxX) this->x = this->maxX;
            this->bounceX = -tiltX;
          }

          if (this->y - this->promien < 0 || this->y + this->promien > this->maxY) {
            if (this->y < 0) this->y = 0;
            if (this->y > this->maxY) this->y = this->maxY;
            this->bounceY = -tiltY;
          }

          this->port = (int)(this->y / 32);
          i2c.kanaly[0].porty[port].screen.przerysuj = true;

          if (this->port != this->previousPort) {
            if (this->previousPort != -1)
              i2c.kanaly[0].porty[previousPort].screen.przerysuj = true;
            this->previousPort = this->port;
          }
        }
      }

      void inicjuj() {
        this->indeksCzujnikaNachylenia = i2c.znajdzCzujnik("czujnik-nachylenia");
        if (this->version == "3") 
          this->maxY = 95;
        if (this->version == "8") 
          this->maxY = 255;
        this->initialised = true;
      }

      int odleglosc(int x1, int y1, int x2, int y2) {
        return sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2));
      }

      void rysuj() {
        if (this->active)
          if (this->odleglosc(this->x, this->y, przestrzenie[0].pointerPositionX, przestrzenie[0].pointerPositionY) < this->promien) {
            for (int i = this->promien; i>0; i--)
              przestrzenie[0].drawCircle(this->x, this->y, i);
          } else 
            przestrzenie[0].drawCircle(this->x, this->y, this->promien);
      }

    Gravity() {
      this->name = "grawitacja";
    }
};
