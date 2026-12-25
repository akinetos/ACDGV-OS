class latarka: public program {
  	public:
		void rysuj() {
			if (this->active)
                for (int p=0; p<8; p++) {
					ekran & oled = i2c.kanaly[0].porty[p].screen;
					if (oled.needsRefresh)
                        oled.ssd1306.fillRect(0, 0, 128, 32, SSD1306_WHITE);
				}
		}

		latarka() {
			this->name = "latarka";
		}
};
