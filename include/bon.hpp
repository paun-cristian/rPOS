#include "produs.hpp"

class Bon {
	Produs* produse{nullptr};

	public:
		virtual ~Bon() = default;
		virtual void print() const = 0;
};

class BonBar : public Bon {
	public:
		void print() const override;
};

class BonBucatarie : public Bon {
	public:
		void print() const override;
};

class BonPlata : public Bon {
	public:
		void print() const override;
};
