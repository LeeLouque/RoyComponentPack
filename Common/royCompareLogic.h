//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#pragma once

#ifndef _ROY_COMPARE_LOGIC_H_
#define _ROY_COMPARE_LOGIC_H_
#include "royDefs.h"

roy_namespace_start
//==================================================================
enum CompareType {
	CompareType_Equal,
	CompareType_NotEqual,
	CompareType_LessThan,
	CompareType_GreaterThan,
	CompareType_LessThanOrEqual,
	CompareType_GreaterThanOrEqual
};
//------------------------------------------------------------------
template<typename object_t>
static inline bool Compare(const int compType, const object_t valA, const object_t valB) {
	if (compType == CompareType_Equal)
		return valA == valB;
	else if (compType == CompareType_NotEqual)
		return valA != valB;
	else if (compType == CompareType_LessThan)
		return valA < valB;
	else if (compType == CompareType_GreaterThan)
		return valA > valB;
	else if (compType == CompareType_LessThanOrEqual)
		return valA <= valB;
	else if (compType == CompareType_GreaterThanOrEqual)
		return valA >= valB;

	return false;
}

//==================================================================
enum LogicType {
	LogicType_AND,
	LogicType_OR,
	LogicType_NAND,
	LogicType_NOR
};
//------------------------------------------------------------------
static inline bool Logic(const int logicType, const bool valA, const bool valB) {
	if (logicType == LogicType_AND)
		return valA && valB;
	else if (logicType == LogicType_OR)
		return valA || valB;
	else if (logicType == LogicType_NAND)
		return !(valA && valB);
	else if (logicType == LogicType_NOR)
		return !(valA || valB);

	return false;
}
//==================================================================
roy_namespace_end
#endif // _ROY_COMPARE_LOGIC_H_
