//#include <hash_map>
#include <stdio.h>
#include <vector>
#include <memory>
#include <string>

class Produkt {
	std::string nazev;
	double cena;
};

class ObjednavkaPolozka {
	Produkt produkt;
	int mnozstvi;
};



class Doprava {
public:
	virtual double cena(double cenaZbozi) const = 0;
};

class Posta : public Doprava {
public:
	double cena(double cenaZbozi) const override { return cenaZbozi >= 2000 ? 0 : 99; }
};

class Kuryr : public Doprava {
public: 
	double cena(double) const override { return 149; }
};

class Osobni : public Doprava {
public:
	double cena(double) const override { return 0; }
};



class Platba {
public:
	virtual ~Platba() = default;
	virtual double poplatek(double cena) const = 0;
};

class Kartou : public Platba {
public:
	double poplatek(double cena) const override { return cena * 0.02; }
};

class Dobirka : public Platba {
public:
	double poplatek(double) const override { return 40; }
};

class Prevod : public Platba {
public:
	double poplatek(double) const override { return 0; }
};



class Sleva {
public:
	virtual ~Sleva() = default;
	virtual double uplatni(double cenaZbozi) const = 0;
};

class Procentualni : public Sleva {
public:
	double procenta;
	double uplatni(double cenaZbozi) const override { return cenaZbozi * (1 - procenta / 100); }
};

class Kupon : public Sleva {
public:
	double hodnota;
	double uplatni(double cenaZbozi) const override {
		if (cenaZbozi - hodnota <= 0) { return 0; }
		return cenaZbozi - hodnota;
	}
};


class Objednavka {
	//Map<Produkt, int> produkty;
	std::vector<ObjednavkaPolozka> produkty;
	//Doprava* doprava;
	std::shared_ptr<Doprava> doprava;
	std::shared_ptr<Platba> platba;
	std::shared_ptr<Sleva> sleva;

public:
	void pridejProdukt(ObjednavkaPolozka p) { produkty.push_back(std::move(p)); }
	void setDoprava(std::shared_ptr<Doprava> doprava) { doprava = std::move(doprava); }
	void setPlatba(std::shared_ptr<Platba> platba) { platba = std::move(platba); }
	void setSleva(std::shared_ptr<Sleva> sleva) { sleva = std::move(sleva); }
};


int main() {
	ObjednavkaPolozka polozka;
	Objednavka o;

	o.setDoprava(std::make_shared<Posta>());
	o.setDoprava(std::make_shared<Kuryr>());
}
