#ifndef UCTY_H
#define UCTY_H

#include <string>
#include <stdexcept>


class Ucet {
protected:
	std::string majitel;
	double zustatek;


public:
	std::string majitel_() {
		return majitel;
	}

	double zustatek_() {
		return zustatek;
	}

	void vyber(double amount);
	void vlozit(double amount);
	virtual void uzaverka() = 0;
	virtual bool limit() = 0;
	virtual std::string typ() = 0;
};

class Bezny : public Ucet {
private:
	double precerpani;
public:
	Bezny(const std::string majitel, double zustatek, double precerpani) {
		this->majitel = majitel;
		this->zustatek = zustatek;
		if (precerpani < 0) {
			throw std::invalid_argument("Precerpani nesmi byt zaporne.");
		}
		this->precerpani = precerpani;
	}

	virtual void uzaverka() override {
		zustatek = zustatek - 50;
	}

	virtual bool limit() override {
		return zustatek + precerpani;
	}

	virtual std::string typ() override {
		return "Bezny";
	}
};


class Sporici : public Ucet {
public:
	Sporici(const std::string majitel, double zustatek) {
		this->majitel = majitel;
		this->zustatek = zustatek;
	}

	virtual void uzaverka() override {
		zustatek = zustatek + (zustatek / 100);
	}

	virtual bool limit() override {
		return zustatek;
	}

	virtual std::string typ() override {
		return "Sporici";
	}
};

#endif 
