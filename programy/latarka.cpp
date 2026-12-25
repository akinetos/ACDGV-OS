class latarka: public program {
  	public:
		void rysuj() {
			if (this->active)
                for (int i=0; i<8; i++)
                    if (i2c.kanaly[0].porty[i].screen.needsRefresh)
                        i2c.kanaly[0].porty[i].screen.ssd1306.fillRect(0, 0, 128, 32, SSD1306_WHITE);
		}

		latarka() {
			this->name = "latarka";
		}
};
