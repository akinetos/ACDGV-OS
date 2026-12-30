class Gravity:public program {
    public:
      int x = 64;
      int y = 128;

      int maxX = 127;
      int maxY = 255;

      int bounceX = 0;
      int bounceY = 0;

      int port = -1;
      int previousPort = -1;
      int promien = 15;

      int gestureTimestamp = 0;
      String gestureDirection = "";
      String version = "8";

      int deviceIndexAccelerometer = -1;

      void aktualizuj() {
        if (this->active) {
          int speed = 30;//(this->option + 1) * 10;
          int tiltX = 0;
          int tiltY = 0;

          if (this->deviceIndexAccelerometer > -1) {
            tiltX -= (int)(i2c.czujniki[this->deviceIndexAccelerometer]->czytajLiczbe("x") * speed);
            tiltY += (int)(i2c.czujniki[this->deviceIndexAccelerometer]->czytajLiczbe("y") * speed);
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
        }
      }

      void inicjuj() {
        this->deviceIndexAccelerometer = i2c.znajdzCzujnik("czujnik-nachylenia");
        
        if (this->version == "3") 
          this->maxY = 95;
        if (this->version == "8") 
          this->maxY = 255;
        this->initialised = true;
      }

      void rysuj() {
        if (this->active) {
          przestrzen & surface = przestrzenie[0];
          if (this->port != this->previousPort) {
            if (this->previousPort != -1)
              i2c.kanaly[surface.channel].porty[this->previousPort].screen.clear();
            this->previousPort = this->port;
          }
          surface.drawCircle(this->x, this->y, this->promien);
        }
      }

    Gravity() {
      this->name = "grawitacja";
    }
};
