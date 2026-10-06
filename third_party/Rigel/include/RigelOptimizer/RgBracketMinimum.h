#pragma once
#include "RgSingleValuedCostFunction.h"


namespace rg
{

	rgPointerDeclaration(Bracket);
	class RIGELOPTIMIZER_API Bracket
	{
	public:
		using Self = Bracket;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		static Pointer New(
			const VectorXf& _org,
			const VectorXf& _dir,
			double _x_1,
			double _x_2,
			double _x_opt,
			double _f_1,
			double _f_2,
			double _f_opt)
		{
			return std::make_shared<Self>(_org, _dir, _x_1, _x_2, _x_opt, _f_1, _f_2, _f_opt);
		}

		Bracket() {
			x_1 = x_2 = x_opt = 0.0;
			f_1 = f_2 = f_opt = 0.0;
			num_iter = 0;
			num_func_eval = 0;
		}
		Bracket(
			const VectorXf& _org,
			const VectorXf& _dir,
			double _x_1,
			double _x_2,
			double _x_opt,
			double _f_1,
			double _f_2,
			double _f_opt) : 
			org(_org),
			dir(_dir),
			x_1(_x_1),
			x_2(_x_2),
			x_opt(_x_opt),
			f_1(_f_1),
			f_2(_f_2),
			f_opt(_f_opt),
			num_iter(0),
			num_func_eval(0)
		{
		}

		inline VectorXf getPoint1() const { return org + dir * (float)x_1; }
		inline VectorXf getPoint2() const { return org + dir * (float)x_2; }
		inline VectorXf getPointOptimal() const { return org + dir * (float)x_opt; }
		inline VectorXf getPoint(double x) const { return org + dir * (float)x; }

		VectorXf org;
		VectorXf dir;
		double x_1;
		double x_2;
		double x_opt;
		double f_1;
		double f_2;
		double f_opt;
		int num_iter;
		int num_func_eval;
	};

	inline std::ostream& operator<<(std::ostream& os, Bracket& val) {
		os << "x [" << val.getPoint1() << "] ->(" << val.f_1 << "), [" << val.getPoint2() << "]->(" << val.f_2 << "), optimal : [" << val.getPointOptimal() << "]->(" << val.f_opt << ")";
		return os;
	}


	struct MinimumPosition
	{
		MinimumPosition(){}
		MinimumPosition(double _x, double _fx, const VectorXf& _p) : x(_x), fx(_fx), optimal_pos(_p){}
		VectorXf optimal_pos;
		double x;
		double fx;
	};

	class RIGELOPTIMIZER_API BracketMinimum
	{
	public:
		static BracketPtr execute(SingleValuedCostFunction* costfunc, 
			const VectorXf& org, const VectorXf& dir, double x1, double x2, double f1, double f2);
	};



	class RIGELOPTIMIZER_API GoldenSectionSearch
	{
	public:
		static MinimumPosition execute(SingleValuedCostFunction* costfunc, int maxIter, BracketPtr bracket, double stepTol);
	};
}


inline rg::BracketPtr rgBracketMinimum(rg::SingleValuedCostFunction* costfunc, const rg::VectorXf& org, const rg::VectorXf& dir, double x1, double x2, double f1 = 0.0f, double f2 = 0.0f)
{
	return rg::BracketMinimum::execute(costfunc, org, dir, x1, x2, f1, f2);
}