#pragma once
#include <ostream>

class liczba_zespolona {
private:
	double m_czesc_rzeczywista;
	double m_czesc_urojona;
public:
	void set_czesc_rzeczywista(double czesc_rzeczywista);
	void set_czesc_urojona(double czesc_urojona);
	double get_czesc_rzeczywista() const;
	double get_czesc_urojona() const;

	operator double() const;
	liczba_zespolona operator+(const liczba_zespolona& liczba_zesp);
	liczba_zespolona operator-(const liczba_zespolona& liczba_zesp);
	liczba_zespolona operator*(const liczba_zespolona& liczba_zesp);
	liczba_zespolona operator/(const liczba_zespolona& liczba_zesp);
	friend std::ostream& operator<< (std::ostream& str, const liczba_zespolona& liczba_zesp);
	liczba_zespolona();
	liczba_zespolona(double czesc_rzeczywista, double czesc_urojona = 0.0); // konwersja niejawna
};
