#pragma once

namespace rg
{
	/// @ingroup RegEnum
	/// @brief	OptimizerStopContition. Indicates the cause of termination of the optimization algorithm.
	enum class OptimizerStopContition {
		CostFunctionTolerance,	///< Terminated because the difference in cost function between iterations is less than the specified tolerance
		PositionTolerance,		///< Terminated because the difference in Parameter(Position) Vector between iterations is less than the specified Tolerance.
		MaximumIteration,		///< Terminated because the maximum number of iterations is reached.
		CostFunctionError,		///< Terminated because the maximum number of iterations is reached.
		StepTooSmall,			///< An error occurred while measuring Cost Function (Metric) and terminated.
		OtherError
	};
}
