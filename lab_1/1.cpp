#include <iostream>
#include <random>
#include <fstream>

struct AbstractDice {
	virtual unsigned roll() = 0;
	virtual ~AbstractDice() = default;
};

class Dice: public AbstractDice {
public:
	Dice(unsigned max, unsigned seed): max(max), dstr(1, max), reng(seed) {}
	unsigned roll() override {
		return dstr(reng);
	}
private:
	unsigned max;
	std::uniform_int_distribution<unsigned> dstr;
	std::default_random_engine reng;
};

class ThreeDicePool: public AbstractDice {
public:
	ThreeDicePool(AbstractDice &d1, AbstractDice &d2, AbstractDice &d3): d1(d1), d2(d2), d3(d3)	{}
	unsigned roll() override {
		return d1.roll() + d2.roll() + d3.roll();
	}
private:
	AbstractDice &d1, &d2, &d3;
};

class PenaltyDice: virtual public AbstractDice {
public:
	PenaltyDice(AbstractDice &d): d(d) {}
	unsigned roll() override {
		return std::min(d.roll(), d.roll());
	}
private:
	AbstractDice &d;
};

class BonusDice: virtual public AbstractDice {
public:
	BonusDice(AbstractDice &d): d(d) {}
	unsigned roll() override {
		return std::max(d.roll(), d.roll());
	}
private:
	AbstractDice &d;
};

class DoubleDice1: public PenaltyDice, public BonusDice {
public:
	DoubleDice1(AbstractDice &d): PenaltyDice(d), BonusDice(d) {}
	unsigned roll() override {
		return PenaltyDice::roll() + BonusDice::roll();
	}
};

class DoubleDice2: public AbstractDice {
public:
	DoubleDice2(AbstractDice &d): penalty(d), bonus(d) {}
	unsigned roll() override {
		return penalty.roll() + bonus.roll();
	}
private:
	PenaltyDice penalty;
	BonusDice bonus;
};

double expected_value(AbstractDice &d, unsigned number_of_rolls) {
	auto accum = 0llu;
	for(unsigned i = 0; i < number_of_rolls; ++i) {
		accum += d.roll();
	}
	return static_cast<double>(accum) / static_cast<double>(number_of_rolls);
}

double value_probability(unsigned value, AbstractDice &d, unsigned number_of_rolls) {
	unsigned count = 0;
	for(unsigned i = 0; i < number_of_rolls; ++i) {
		if(d.roll() == value) {
			count++;
		}
	}
	return static_cast<double>(count) / static_cast<double>(number_of_rolls);
}

int main()
{
	unsigned D100seed;
	std::cin >> D100seed;
	unsigned D6seed1;
	std::cin >> D6seed1;
	unsigned D6seed2;
	std::cin >> D6seed2;
	unsigned D6seed3;
	std::cin >> D6seed3;

	AbstractDice *D100 = new Dice(100, D100seed);
	AbstractDice *firstD6 = new Dice(6, D6seed1);
	AbstractDice *secondD6 = new Dice(6, D6seed2);
	AbstractDice *thirdD6 = new Dice(6, D6seed3);
	AbstractDice *ThreeD6 = new ThreeDicePool(*firstD6, *secondD6, *thirdD6);
	AbstractDice *PenaltyD100 = new PenaltyDice(*D100);
	AbstractDice *BonusD100 = new BonusDice(*D100);
	AbstractDice *Penalty3D6 = new PenaltyDice(*ThreeD6);
	AbstractDice *Bonus3D6 = new BonusDice(*ThreeD6);
	AbstractDice *Double1D100 = new DoubleDice1(*D100);
	AbstractDice *Double2D100 = new DoubleDice2(*D100);

	std::ofstream distributionD100("distributionD100.txt");
	std::ofstream expectationD100("expectationD100.txt");
	std::ofstream distribution3D6("distribution3D6.txt");
	std::ofstream expectation3D6("expectation3D6.txt");
	std::ofstream distributionPenaltyD100("distributionPenaltyD100.txt");
	std::ofstream distributionBonusD100("distributionBonusD100.txt");
	std::ofstream distributionPenalty3D6("distributionPenalty3D6.txt");
	std::ofstream distributionBonus3D6("distributionBonus3D6.txt");
	std::ofstream distributionDouble1D100("distributionDouble1D100.txt");
	std::ofstream expectationDouble1D100("expectationDouble1D100.txt");
	std::ofstream distributionDouble2D100("distributionDouble2D100.txt");
	std::ofstream expectationDouble2D100("expectationDouble2D100.txt");

	for(unsigned i = 1; i <= 100; i++) {
		distributionD100 << i << ' ' << value_probability(i, *D100, 10000) << '\n';
		distributionPenaltyD100 << i << ' ' << value_probability(i, *PenaltyD100, 10000) << '\n';
		distributionBonusD100 << i << ' ' << value_probability(i, *BonusD100, 10000) << '\n';
	}

	for(unsigned i = 3; i <= 18; i++) {
		distribution3D6 << i << ' ' << value_probability(i, *ThreeD6, 10000) << '\n';
		distributionPenalty3D6 << i << ' ' << value_probability(i, *Penalty3D6, 10000) << '\n';
		distributionBonus3D6 << i << ' ' << value_probability(i, *Bonus3D6, 10000) << '\n';
	}

	for(unsigned i = 2; i <= 200; i++) {
		distributionDouble1D100 << i << ' ' << value_probability(i, *Double1D100, 10000) << '\n';
		distributionDouble2D100 << i << ' ' << value_probability(i, *Double2D100, 10000) << '\n';
	}

	for(int i = 10; i <= 10000; i += 10) {
		expectationD100 << i << ' ' << expected_value(*D100, i) << '\n';
		expectation3D6 << i << ' ' << expected_value(*ThreeD6, i) << '\n';
		expectationDouble1D100 << i << ' ' << expected_value(*Double1D100, i) << '\n';
		expectationDouble2D100 << i << ' ' << expected_value(*Double2D100, i) << '\n';
	}

	distributionD100.close();
	expectationD100.close();
	distribution3D6.close();
	expectation3D6.close();
	distributionPenaltyD100.close();
	distributionBonusD100.close();
	distributionPenalty3D6.close();
	distributionBonus3D6.close();
	distributionDouble1D100.close();
	expectationDouble1D100.close();
	distributionDouble2D100.close();
	expectationDouble2D100.close();

	delete Double1D100;
	delete Double2D100;
	delete PenaltyD100;
	delete BonusD100;
	delete Penalty3D6;
	delete Bonus3D6;
	delete ThreeD6;
	delete D100;
	delete firstD6;
	delete secondD6;
	delete thirdD6;

	return 0;
}