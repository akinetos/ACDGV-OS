class ustawienia: public program {
  	public:
		int liczba = 0;

		void aktualizuj() {
			if (this->active) {
				if (this->option > 0) {
					this->liczba = this->option;
					this->option = 0;
					i2c.kanaly[0].porty[7].screen.przerysuj = true;
				}
			}
		}

		void rysuj() {
			if (this->active) {
				if (i2c.kanaly[0].porty[7].screen.przerysuj) {
					i2c.kanaly[0].porty[7].screen.printText((String)this->liczba);
				}
			}
		}

		ustawienia() {
			this->name = "ustawienia";
		}
};
