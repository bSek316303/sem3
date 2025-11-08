#include "Wybor.h"

using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczaæ pomiêdzy #ifdef a #endif.
*/

#ifdef Zad_4_1

#include <vector>
#include <random>
#include <list>

struct Test {
	int calkowita;
	double rzeczywista;
	Test() {
		random_device generator;
		uniform_int_distribution<int> uniDistInt(0, 9);
		uniform_real_distribution<double> uniDistDouble(0, 3);
		calkowita = uniDistInt(generator);
		rzeczywista = uniDistDouble(generator);
	};
};

std::ostream& operator<<(std::ostream& str, const Test& t) {
	str << "test: " << t.calkowita << " , " << t.rzeczywista << "\n";
	return str;
}

template <typename T>
class sprawdzKtoraWieksza {
	bool sprawdzCalkowite;

	template<typename new_T>
	void ustawZmienna() {
		if (std::is_same<new_T, int>::value) sprawdzCalkowite = true;
		else if (std::is_same<new_T, double>::value) sprawdzCalkowite = false;
		else throw std::invalid_argument("Podano nieprawidlowy typ!\n");
	}
public:
	sprawdzKtoraWieksza() { ustawZmienna<T>(); }
	template<typename new_T>
	void zmienZmiennaSprawdzana() { ustawZmienna<new_T>(); }

	bool operator()(const Test& t1, const Test& t2) {
		if (sprawdzCalkowite) return (t1.calkowita > t2.calkowita);
		else return (t1.rzeczywista > t2.rzeczywista);
	}
};

std::ostream& operator<< (std::ostream& str, std::vector<Test> testy) {
	for (auto t : testy) {
		str << t;
	}
	return str;
}

int main()
{
	Test t1;
	Test t2;
	Test t3;
	Test t4;
	Test t5;
	std::vector<Test> testy = { t1,t2,t3,t4,t5 };
	std::cout << testy;
	sprawdzKtoraWieksza<int> funInt;
	sprawdzKtoraWieksza<double> funDouble;
	std::sort(testy.begin(), testy.end(), funInt);
	std::cout << "Posortowane wzgledem int:\n";
	std::cout << testy;
	std::sort(testy.begin(), testy.end(), funDouble);
	std::cout << "Posortowane wzgledem double:\n";
	std::cout << testy;
}

#endif

#ifdef Zad_4_2

#include <list>
#include <random>

bool czyNieParzysta(int liczba) {
	return liczba % 2 != 0;
}

int main()
{
	std::list<int> lista;
	int liczbaDodana = 0;
	random_device generator;
	uniform_int_distribution<int> uniDistInt(0, 9);
	while (std::count(lista.begin(), lista.end(), liczbaDodana) < 3) {
		liczbaDodana = uniDistInt(generator);
		lista.push_back(liczbaDodana);
	}
	for (auto l : lista) {
		std::cout << l << "\n";
	}
	lista.sort();
	lista.unique();
	std::cout << "po wyczyszczeniu!\n";
	for (auto l : lista) {
		std::cout << l << "\n";
	}
	std::vector<int> vec(lista.rbegin(), lista.rend());
	std::cout << "wektor:\n";
	for (auto v : vec) {
		std::cout << v << "\n";
	}
	std::replace_if(vec.begin(), vec.end(), czyNieParzysta, 0);
	std::cout << "wektor po zmianie:\n";
	for (auto v : vec) {
		std::cout << v << "\n";
	}
}

#endif

#ifdef Zad_4_4

#include <vector>
#include <string>
#include <utility>
#include <tuple>
#include <functional>
#include <algorithm>

enum class TypPaczki
{
	zwykla,
	priorytetowa,
	ekspresowa,
};

class Paczka
{
	friend class Testy;
	double m_waga;
	double m_wymiary[3];
	std::string m_adres;
	TypPaczki m_typ;
	double nieUjemna(double wart) noexcept
	{
		return (wart > 0) ? wart : 0;
	}
public:
	bool operator==(const Paczka& p) const {
		return (m_waga == p.m_waga &&
			m_wymiary[0] == p.m_wymiary[0] &&
			m_wymiary[1] == p.m_wymiary[1] &&
			m_wymiary[2] == p.m_wymiary[2] &&
			m_adres == p.m_adres &&
			(int)m_typ == (int)p.m_typ);
	}
	Paczka(double wg, double wys, double sz, double gl, std::string adr, TypPaczki typ)
	{
		setWaga(wg); setWymiary(wys, sz, gl); setAdres(adr), setTyp(typ);
	}
	void setWaga(double w) noexcept
	{
		m_waga = nieUjemna(w);
	}
	void setWymiary(double w, double sz, double gl) noexcept
	{
		m_wymiary[0] = nieUjemna(w);
		m_wymiary[1] = nieUjemna(sz);
		m_wymiary[2] = nieUjemna(gl);
	}
	//Seter przenosz¹cy  (argument adr jest lokaln¹ kopi¹, wiêc mo¿emy jej treœæ przenieœæ do pola m_adres)
	void setAdres(std::string adr) noexcept
	{
		m_adres = std::move(adr);
	}
	void setTyp(TypPaczki typ) noexcept
	{
		m_typ = typ;
	}
	double getWaga() const noexcept { return m_waga; }
	double getWysokosc() const noexcept { return m_wymiary[0]; }
	double getSzerokosc() const noexcept { return m_wymiary[1]; }
	double getGlebokosc() const noexcept { return m_wymiary[2]; }
	std::string getAdres() const noexcept { return m_adres; }
	TypPaczki getTyp() const noexcept { return m_typ; }
};

bool neutralny(const Paczka& p) { return true; }
bool lekkaPaczka(const Paczka& p) { return (p.getWaga() < 1.0); }
class wagaPonizej {
	double m_waga;
public:
	wagaPonizej() = delete;
	wagaPonizej(double waga) {
		setWaga(waga);
	}
	void setWaga(double waga) {
		if (waga < 0.0) waga = std::abs(waga);
		if (waga < 1e-8) waga = 1.0;
		m_waga = waga;
	}
	bool operator()(const Paczka& p) {
		return p.getWaga() < m_waga;
	}
};

auto filtruj(const std::vector<Paczka>& paczki, 
	std::function<bool(const Paczka& p)>f1, 
	std::function<bool(const Paczka& p)>f2, 
	std::function<bool(const Paczka& p)>f3) 
{
	std::vector<Paczka> result;
	std::vector<int> liczebnosci(3, 0);
	for (auto& p : paczki) {
		if (f1(p) && f2(p) && f3(p)) result.push_back(p);
		if (f1(p)) liczebnosci[0]++;
		if (f2(p)) liczebnosci[1]++;
		if (f3(p)) liczebnosci[2]++;
	}
	return std::make_tuple(std::move(result), std::move(liczebnosci));
}

auto filtruj(const std::vector<Paczka>& paczki, const std::vector<std::function<bool(const Paczka& p)>> predykaty) {
	std::vector<Paczka> result;
	std::vector<int> liczebnosci(predykaty.size(), 0);
	for (auto& p : paczki) {
		bool spelnioneKryteria = true;
		for (int i = 0; i < predykaty.size(); i++) {
			if (predykaty[i](p)) liczebnosci[i]++;
			else spelnioneKryteria = false;
		}
		if (spelnioneKryteria) result.push_back(p);
	}
	return std::make_tuple(std::move(result), std::move(liczebnosci));
}

std::vector<Paczka> tworzTabliceTestowa()
{
	std::vector<Paczka> tablica =
	{
		{ 30.0, 0.4, 0.5, 0.6, "ul. ... Katowice ...", TypPaczki::zwykla },
		{ 20.0, 0.2, 0.5, 0.6, "ul. ... Bytom ...", TypPaczki::zwykla },
		{ 15.0, 0.2, 0.5, 0.6, "ul. ... Bytom ...", TypPaczki::priorytetowa },
		{ 20.0, 0.3, 0.3, 0.2, "ul. ... Szczecin ...", TypPaczki::zwykla },
		{ 120.0, 0.8, 1.5, 1.6, "ul. ... Gdansk ...", TypPaczki::zwykla },
		{ 0.5, 0.1, 0.2, 0.2, "ul. ... Poznan ...", TypPaczki::ekspresowa },
		{ 1.5, 0.2, 0.2, 0.2, "ul. ... Katowice ...", TypPaczki::ekspresowa },
		{ 11.5, 0.5, 1.2, 1.2, "ul. ... Katowice ...", TypPaczki::priorytetowa },
		{ 3.0, 0.7, 1.0, 1.2, "ul. ... Kielce ...", TypPaczki::ekspresowa },
		{ 11.5, 0.5, 1.2, 1.2, "ul. ... Tarnow ...", TypPaczki::zwykla },
		{ 0.5, 0.4, 0.5, 0.6, "ul. ... Krakow ...", TypPaczki::zwykla },
		{ 20.0, 0.2, 5.5, 9.6, "ul. ... Warszawa ...", TypPaczki::priorytetowa },
		{ 15.0, 0.2, 0.5, 0.6, "ul. ... Walbrzych ...", TypPaczki::priorytetowa },
		{ 20.0, 0.3, 0.3, 0.2, "ul. ... Gdynia ...", TypPaczki::ekspresowa },
		{ 66.5, 0.8, 1.5, 1.6, "ul. ... Gdansk ...", TypPaczki::zwykla },
		{ 0.7, 0.1, 0.2, 1.2, "ul. ... Elk ...", TypPaczki::ekspresowa },
		{ 5.5, 2.2, 1.2, 0.2, "ul. ... Pyzowice ...", TypPaczki::zwykla },
		{ 13.5, 0.5, 1.2, 3.2, "ul. ... Maslow ...", TypPaczki::priorytetowa },
		{ 15.5, 1.2, 0.2, 1.2, "ul. ... Sobkow ...", TypPaczki::ekspresowa },
		{ 100.0, 0.5, 1.2, 1.2, "ul. ... Zakopane ...", TypPaczki::priorytetowa },
	};
	return std::move(tablica);
}

class Testy {
public:
	static void uruchom_wszystkie_testy() {
		test_modyfikacji_wektora_danych_1();
		test_modyfikacji_wektora_danych_2();
		test_modyfikacji_wektora_danych_3();
		test_modyfikacji_wektora_danych_4();
		test_modyfikacji_wektora_danych_5();
		test_modyfikacji_wektora_danych_6();
	}
private:
	static void test_modyfikacji_wektora_danych_1() {
		try {
			std::vector<Paczka> paczki = tworzTabliceTestowa();
			auto test = filtruj(paczki, neutralny, neutralny, neutralny);
			if (std::get<0>(test) == paczki) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_modyfikacji_wektora_danych_2() {
		try {
			std::vector<Paczka> paczki = tworzTabliceTestowa();
			Paczka p(100.0, 0.5, 1.2, 1.2, "ul. ... Zakopane ...", TypPaczki::ekspresowa);
			paczki.push_back(p); // upewniam sie ze bedzie paczka ekspresowa
			auto test = filtruj(paczki, [typ = TypPaczki::ekspresowa](const Paczka& p) {return p.getTyp() != typ; }, neutralny, neutralny);
			auto paczkiPoFiltracji = std::get<0>(test);
			if (std::count_if(paczkiPoFiltracji.begin(), paczkiPoFiltracji.end(), 
				[typ = TypPaczki::ekspresowa](const Paczka& p) {return p.getTyp() == typ; }) == 0) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_modyfikacji_wektora_danych_3() {
		try {
			std::vector<Paczka> paczki = tworzTabliceTestowa();
			auto doMiasta = [miasto = "Bytom"](const Paczka& p) -> bool { return (p.getAdres().find(miasto) != std::string::npos); };
			wagaPonizej wagaPonizej30(30.0);
			auto test = filtruj(paczki, doMiasta, wagaPonizej30, neutralny);
			auto paczkiPoFiltracji = std::get<0>(test);
			for (auto p : paczkiPoFiltracji) {
				if (p.getAdres().find("Bytom") == std::string::npos && p.getWaga() >= 30.0) {
					std::cout << "FAIL!\n";
					return;
				}
			}
			std::cout << "OK!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_modyfikacji_wektora_danych_4() {
		try {
			std::vector<Paczka> paczki = tworzTabliceTestowa();
			auto doObjetosci = [objetosc = 0.006](const Paczka& p) -> bool { 
				return (p.getGlebokosc() * p.getSzerokosc() * p.getWysokosc() < objetosc); 
				};
			auto test = filtruj(paczki, doObjetosci, neutralny, neutralny);
			auto paczkiPoFiltracji = std::get<0>(test);
			for (auto p : paczkiPoFiltracji) {
				if (p.getGlebokosc() * p.getSzerokosc() * p.getWysokosc() > 0.006) {
					std::cout << "FAIL!\n";
				}
			}
			std::cout << "OK!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_modyfikacji_wektora_danych_5() {
		try {
			std::vector<Paczka> paczki = tworzTabliceTestowa();
			Paczka p1(50.0, 0.5, 1.2, 1.2, "ul. ... Zakopane ...", TypPaczki::priorytetowa);
			Paczka p2(40.0, 0.5, 1.2, 1.2, "ul. ... Zakopane ...", TypPaczki::priorytetowa);
			Paczka p3(30.0, 0.5, 1.2, 1.2, "ul. ... Zakopane ...", TypPaczki::priorytetowa);
			Paczka p4(20.0, 0.5, 1.2, 1.2, "ul. ... Zakopane ...", TypPaczki::priorytetowa);
			Paczka p5(30.0, 0.5, 1.2, 1.2, "ul. ... Zakopane ...", TypPaczki::priorytetowa);
			paczki.push_back(p1); paczki.push_back(p2); paczki.push_back(p3), paczki.push_back(p4), paczki.push_back(p5);

			auto doObjetosci = [objetosc = 10](const Paczka& p) -> bool {
				return (p.getGlebokosc() * p.getSzerokosc() * p.getWysokosc() < objetosc);
				};
			auto doMiasta = [miasto = "Zakopane"](const Paczka& p) -> bool { return (p.getAdres().find(miasto) != std::string::npos); };
			wagaPonizej wagaPonizej60(60.0);
			auto test = filtruj(paczki, { doObjetosci, [typ = TypPaczki::priorytetowa](const Paczka& p) {return p.getTyp() == typ; }, doMiasta, wagaPonizej60 });
			auto paczkiPoFiltracji = std::get<0>(test);
			if (paczkiPoFiltracji.size() == 5) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_modyfikacji_wektora_danych_6() {
		try {
			std::vector<Paczka> paczki = tworzTabliceTestowa();
			auto test = filtruj(paczki, {});
			if (std::get<0>(test) == paczki) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}

};

int main()
{
	auto doMiasta = [miasto = "Katowice"](const Paczka& p) -> bool { return (p.getAdres().find(miasto) != std::string::npos); };
	auto typ = [typ = TypPaczki::zwykla](const Paczka& p) -> bool { return (p.getTyp() == typ); };
	wagaPonizej wagaPonizej50(50.0);
	Testy::uruchom_wszystkie_testy();
}

#endif

#ifdef Zad_4_5

#include <vector>
#include <algorithm>

class sortuj {
private:
	bool czyMalejaco;
	const type_info* typ = nullptr;
	template<typename T>
	void ustawTyp() {
		typ = &typeid(T);
	}
public:
	sortuj() { czyMalejaco = false; }
	sortuj(bool malejaco) { czyMalejaco = malejaco; }
	template<typename T>
	void operator()(std::vector<T>& vec) {
		ustawTyp<T>();
		std::sort(vec.begin(), vec.end(), [](T t1, T t2) {return t1 < t2; });
		if (czyMalejaco) std::reverse(vec.begin(), vec.end());
	}
	void ustawKierunekSortowania(bool malejaco) {
		czyMalejaco = malejaco;
	}
	const std::type_info& zwrocTyp() const { return *typ; };
};

void test_sortuj() {
	try {
		sortuj sortujMalejaco(true);
		std::vector<int> mojWektor{ 1,2,4,3,7,3,3 };
		std::vector<double> mojWektor2{ 1.2, 3.2, 2.5, 2.2 };
		sortujMalejaco(mojWektor);
		if (sortujMalejaco.zwrocTyp() != typeid(int)) {
			std::cout << "FAIL!\n";
			return;
		}
		sortujMalejaco(mojWektor2);
		if (sortujMalejaco.zwrocTyp() != typeid(double)) {
			std::cout << "FAIL!\n";
			return;
		}
		std::cout << "OK!\n";
	}
	catch (...) {
		std::cout << "INTERRUPTED!\n";
	}
}

void test_sortuj_2() {
	try {
		sortuj sortujMalejaco(true);
		std::vector<int> mojWektor{ 1,2,4 };
		sortujMalejaco(mojWektor);
		if (mojWektor[0] == 4 && mojWektor[1] == 2 && mojWektor[2] == 1) std::cout << "OK!\n";
		else std::cout << "FAIL!\n";
	}
	catch (...) {
		std::cout << "INTERRUPTED!\n";
	}
}

int main() {
	test_sortuj();
	test_sortuj_2();
}

#endif