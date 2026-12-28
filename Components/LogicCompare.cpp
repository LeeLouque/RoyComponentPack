//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
#include "../Common/royCompareLogic.h"
using namespace gmpi;
//==================================================================
class LogicCompareVolts final : public Processor {
public:
	//==============================================================
	LogicCompareVolts(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		bool streaming = pinCompareValueA.isStreaming() ||
			             pinCompareValueB.isStreaming();

		if (pinCompareMode == roy::CompareType_Equal)
			setSubProcess(&LogicCompareVolts::subProcessEqual);
		else if (pinCompareMode == roy::CompareType_NotEqual)
			setSubProcess(&LogicCompareVolts::subProcessNotEqual);
		else if (pinCompareMode == roy::CompareType_LessThan)
			setSubProcess(&LogicCompareVolts::subProcessLessThan);
		else if (pinCompareMode == roy::CompareType_GreaterThan)
			setSubProcess(&LogicCompareVolts::subProcessGreaterThan);
		else if (pinCompareMode == roy::CompareType_LessThanOrEqual)
			setSubProcess(&LogicCompareVolts::subProcessLessThanOrEqual);
		else if (pinCompareMode == roy::CompareType_GreaterThanOrEqual)
			setSubProcess(&LogicCompareVolts::subProcessGreaterThanOrEqual);

		pinResultOut.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcessEqual(int sampleFrames) {
		const float* compValA = getBuffer(pinCompareValueA);
		const float* compValB = getBuffer(pinCompareValueB);
		float* __restrict output = getBuffer(pinResultOut);
		const float valTrue = 0.5f;
		const float valFalse = 0.0f;
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			compValA[0] == compValB[0] ? output[0] = valTrue : output[0] = valFalse;
			compValA[1] == compValB[1] ? output[1] = valTrue : output[1] = valFalse;
			compValA[2] == compValB[2] ? output[2] = valTrue : output[2] = valFalse;
			compValA[3] == compValB[3] ? output[3] = valTrue : output[3] = valFalse;

			compValA += 4;
			compValB += 4;
			output += 4;
		}

		while (--remain >= 0) {
			*compValA == *compValB ? *output = valTrue : *output = valFalse;

			++compValA;
			++compValB;
			++output;
		}
	}
	//--------------------------------------------------------------
	void subProcessNotEqual(int sampleFrames) {
		const float* compValA = getBuffer(pinCompareValueA);
		const float* compValB = getBuffer(pinCompareValueB);
		float* __restrict output = getBuffer(pinResultOut);
		const float valTrue = 0.5f;
		const float valFalse = 0.0f;
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			compValA[0] != compValB[0] ? output[0] = valTrue : output[0] = valFalse;
			compValA[1] != compValB[1] ? output[1] = valTrue : output[1] = valFalse;
			compValA[2] != compValB[2] ? output[2] = valTrue : output[2] = valFalse;
			compValA[3] != compValB[3] ? output[3] = valTrue : output[3] = valFalse;

			compValA += 4;
			compValB += 4;
			output += 4;
		}

		while (--remain >= 0) {
			*compValA != *compValB ? *output = valTrue : *output = valFalse;

			++compValA;
			++compValB;
			++output;
		}
	}
	//--------------------------------------------------------------
	void subProcessLessThan(int sampleFrames) {
		const float* compValA = getBuffer(pinCompareValueA);
		const float* compValB = getBuffer(pinCompareValueB);
		float* __restrict output = getBuffer(pinResultOut);
		const float valTrue = 0.5f;
		const float valFalse = 0.0f;
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			compValA[0] < compValB[0] ? output[0] = valTrue : output[0] = valFalse;
			compValA[1] < compValB[1] ? output[1] = valTrue : output[1] = valFalse;
			compValA[2] < compValB[2] ? output[2] = valTrue : output[2] = valFalse;
			compValA[3] < compValB[3] ? output[3] = valTrue : output[3] = valFalse;

			compValA += 4;
			compValB += 4;
			output += 4;
		}

		while (--remain >= 0) {
			*compValA < *compValB ? *output = valTrue : *output = valFalse;

			++compValA;
			++compValB;
			++output;
		}
	}
	//--------------------------------------------------------------
	void subProcessGreaterThan(int sampleFrames) {
		const float* compValA = getBuffer(pinCompareValueA);
		const float* compValB = getBuffer(pinCompareValueB);
		float* __restrict output = getBuffer(pinResultOut);
		const float valTrue = 0.5f;
		const float valFalse = 0.0f;
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			compValA[0] > compValB[0] ? output[0] = valTrue : output[0] = valFalse;
			compValA[1] > compValB[1] ? output[1] = valTrue : output[1] = valFalse;
			compValA[2] > compValB[2] ? output[2] = valTrue : output[2] = valFalse;
			compValA[3] > compValB[3] ? output[3] = valTrue : output[3] = valFalse;

			compValA += 4;
			compValB += 4;
			output += 4;
		}

		while (--remain >= 0) {
			*compValA > *compValB ? *output = valTrue : *output = valFalse;

			++compValA;
			++compValB;
			++output;
		}
	}
	//--------------------------------------------------------------
	void subProcessLessThanOrEqual(int sampleFrames) {
		const float* compValA = getBuffer(pinCompareValueA);
		const float* compValB = getBuffer(pinCompareValueB);
		float* __restrict output = getBuffer(pinResultOut);
		const float valTrue = 0.5f;
		const float valFalse = 0.0f;
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			compValA[0] <= compValB[0] ? output[0] = valTrue : output[0] = valFalse;
			compValA[1] <= compValB[1] ? output[1] = valTrue : output[1] = valFalse;
			compValA[2] <= compValB[2] ? output[2] = valTrue : output[2] = valFalse;
			compValA[3] <= compValB[3] ? output[3] = valTrue : output[3] = valFalse;

			compValA += 4;
			compValB += 4;
			output += 4;
		}

		while (--remain >= 0) {
			*compValA <= *compValB ? *output = valTrue : *output = valFalse;

			++compValA;
			++compValB;
			++output;
		}
	}
	//--------------------------------------------------------------
	void subProcessGreaterThanOrEqual(int sampleFrames) {
		const float* compValA = getBuffer(pinCompareValueA);
		const float* compValB = getBuffer(pinCompareValueB);
		float* __restrict output = getBuffer(pinResultOut);
		const float valTrue = 0.5f;
		const float valFalse = 0.0f;
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			compValA[0] >= compValB[0] ? output[0] = valTrue : output[0] = valFalse;
			compValA[1] >= compValB[1] ? output[1] = valTrue : output[1] = valFalse;
			compValA[2] >= compValB[2] ? output[2] = valTrue : output[2] = valFalse;
			compValA[3] >= compValB[3] ? output[3] = valTrue : output[3] = valFalse;

			compValA += 4;
			compValB += 4;
			output += 4;
		}

		while (--remain >= 0) {
			*compValA >= *compValB ? *output = valTrue : *output = valFalse;

			++compValA;
			++compValB;
			++output;
		}
	}
	//==============================================================
private:
	AudioInPin  pinCompareValueA;
	AudioInPin  pinCompareValueB;
	IntInPin    pinCompareMode;
	AudioOutPin pinResultOut;
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<LogicCompareVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicCompare(DspVolts)" name="Roy Compare(Volts)" category="RoyTech Components/Logic/Logic Compare(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_compare.html">
  <Audio>
	<Pin name="Compare Value A" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Compare Value B" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Compare Mode" datatype="enum" direction="in"
		metadata="Equal,Not Equal,Less Than,Greater Than,Less Than Or Equal,Greater Than Or Equal"
		noAutomation="true"/>
	<Pin name="Result Out" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class LogicCompareDspType : public Processor {
public:
	//==============================================================
	LogicCompareDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		if (pinCompareValueA.isUpdated() ||
			pinCompareValueB.isUpdated() ||
			pinCompareMode.isUpdated()) {
			pinResultOut = roy::Compare<object_t>(pinCompareMode, pinCompareValueA, pinCompareValueB);
		}
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinCompareValueA;
	ControlPin<object_t, PinDirection::In>   pinCompareValueB;
	IntInPin                                 pinCompareMode;
	BoolOutPin                               pinResultOut;
};
//------------------------------------------------------------------
typedef LogicCompareDspType<float>   LogicCompareDspFloat32;
typedef LogicCompareDspType<double>  LogicCompareDspFloat64;
typedef LogicCompareDspType<int32_t> LogicCompareDspInt32;
typedef LogicCompareDspType<bool>    LogicCompareDspBool;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<LogicCompareDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicCompare(DspFloat32)" name="Roy Compare(Float32)" category="RoyTech Components/Logic/Logic Compare(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_compare.html">
  <Audio>
	<Pin name="Compare Value A" datatype="float" direction="in" default="0"/>
	<Pin name="Compare Value B" datatype="float" direction="in" default="0"/>
	<Pin name="Compare Mode" datatype="enum" direction="in"
		metadata="Equal,Not Equal,Less Than,Greater Than,Less Than Or Equal,Greater Than Or Equal"
		noAutomation="true"/>
	<Pin name="Result Out" datatype="bool" direction="out" />
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<LogicCompareDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicCompare(DspFloat64)" name="Roy Compare(Float64)" category="RoyTech Components/Logic/Logic Compare(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_compare.html">
  <Audio>
	<Pin name="Compare Value A" datatype="double" direction="in" default="0"/>
	<Pin name="Compare Value B" datatype="double" direction="in" default="0"/>
	<Pin name="Compare Mode" datatype="enum" direction="in"
		metadata="Equal,Not Equal,Less Than,Greater Than,Less Than Or Equal,Greater Than Or Equal"
		noAutomation="true"/>
	<Pin name="Result Out" datatype="bool" direction="out" />
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<LogicCompareDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicCompare(DspInt32)" name="Roy Compare(Int32)" category="RoyTech Components/Logic/Logic Compare(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_compare.html">
  <Audio>
	<Pin name="Compare Value A" datatype="int" direction="in" default="0"/>
	<Pin name="Compare Value B" datatype="int" direction="in" default="0"/>
	<Pin name="Compare Mode" datatype="enum" direction="in"
		metadata="Equal,Not Equal,Less Than,Greater Than,Less Than Or Equal,Greater Than Or Equal"
		noAutomation="true"/>
	<Pin name="Result Out" datatype="bool" direction="out" />
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<LogicCompareDspBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicCompare(DspBool)" name="Roy Compare(Bool)" category="RoyTech Components/Logic/Logic Compare(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_compare.html">
  <Audio>
	<Pin name="Compare Value A" datatype="bool" direction="in" default="0"/>
	<Pin name="Compare Value B" datatype="bool" direction="in" default="0"/>
	<Pin name="Compare Mode" datatype="enum" direction="in" metadata="Equal,Not Equal" noAutomation="true"/>
	<Pin name="Result Out" datatype="bool" direction="out" />
  </Audio>
</Plugin>
)XML");
}
//==================================================================
#include "helpers/GmpiPluginEditor.h"

using namespace gmpi::editor;
//------------------------------------------------------------------
template<typename object_t>
class LogicCompareGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	LogicCompareGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0 || PinIndex == 1 || PinIndex == 2) {
			pinResultOut = roy::Compare<object_t>(pinCompareMode.value,
				pinCompareValueA.value, pinCompareValueB.value);
		}

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinCompareValueA;
	Pin<object_t>  pinCompareValueB;
	Pin<int>       pinCompareMode;
	Pin<bool>      pinResultOut;
};
//------------------------------------------------------------------
typedef LogicCompareGuiType<float>   LogicCompareGuiFloat32;
typedef LogicCompareGuiType<double>  LogicCompareGuiFloat64;
typedef LogicCompareGuiType<int32_t> LogicCompareGuiInt32;
typedef LogicCompareGuiType<bool>    LogicCompareGuiBool;
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<LogicCompareGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicCompare(GuiFloat32)" name="Roy Compare(Float32)" category="RoyTech Components/Logic/Logic Compare(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_compare.html">
  <GUI>
	<Pin name="Compare Value A" datatype="float" direction="in" default="0"/>
	<Pin name="Compare Value B" datatype="float" direction="in" default="0"/>
	<Pin name="Compare Mode" datatype="enum" direction="in"
		metadata="Equal,Not Equal,Less Than,Greater Than,Less Than Or Equal,Greater Than Or Equal"
		noAutomation="true"/>
	<Pin name="Result Out" datatype="bool" direction="out" />
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r7 = Register<LogicCompareGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicCompare(GuiFloat64)" name="Roy Compare(Float64)" category="RoyTech Components/Logic/Logic Compare(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_compare.html">
  <GUI>
	<Pin name="Compare Value A" datatype="double" direction="in" default="0"/>
	<Pin name="Compare Value B" datatype="double" direction="in" default="0"/>
	<Pin name="Compare Mode" datatype="enum" direction="in"
		metadata="Equal,Not Equal,Less Than,Greater Than,Less Than Or Equal,Greater Than Or Equal"
		noAutomation="true"/>
	<Pin name="Result Out" datatype="bool" direction="out" />
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r8 = Register<LogicCompareGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicCompare(GuiInt32)" name="Roy Compare(Int32)" category="RoyTech Components/Logic/Logic Compare(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_compare.html">
  <GUI>
	<Pin name="Compare Value A" datatype="int" direction="in" default="0"/>
	<Pin name="Compare Value B" datatype="int" direction="in" default="0"/>
	<Pin name="Compare Mode" datatype="enum" direction="in"
		metadata="Equal,Not Equal,Less Than,Greater Than,Less Than Or Equal,Greater Than Or Equal"
		noAutomation="true"/>
	<Pin name="Result Out" datatype="bool" direction="out" />
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r9 = Register<LogicCompareGuiBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicCompare(GuiBool)" name="Roy Compare(Bool)" category="RoyTech Components/Logic/Logic Compare(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_compare.html">
  <GUI>
	<Pin name="Compare Value A" datatype="bool" direction="in" default="0"/>
	<Pin name="Compare Value B" datatype="bool" direction="in" default="0"/>
	<Pin name="Compare Mode" datatype="enum" direction="in"
		metadata="Equal,Not Equal" noAutomation="true"/>
	<Pin name="Result Out" datatype="bool" direction="out" />
  </GUI>
</Plugin>
)XML");
}
//==================================================================
