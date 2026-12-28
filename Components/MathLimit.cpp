//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathLimitVolts final : public Processor {
public:
	//==============================================================
	MathLimitVolts(void) {
		setSubProcess(&MathLimitVolts::subProcess);
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		const bool streaming = pinInput.isStreaming() ||
			                   pinMin.isStreaming() ||
			                   pinMax.isStreaming();

		pinOutput.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcess(int sampleFrames) {
		const float* input = getBuffer(pinInput);
		const float* minVal = getBuffer(pinMin);
		const float* maxVal = getBuffer(pinMax);
		float* __restrict output = getBuffer(pinOutput);
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			output[0] = std::max(minVal[0], std::min(maxVal[0], input[0]));
			output[1] = std::max(minVal[1], std::min(maxVal[1], input[1]));
			output[2] = std::max(minVal[2], std::min(maxVal[2], input[2]));
			output[3] = std::max(minVal[3], std::min(maxVal[3], input[3]));

			output += 4;
			input += 4;
			minVal += 4;
			maxVal += 4;
		}

		while (--remain >= 0) {
			*output++ = std::max(*minVal++, std::min(*maxVal++, *input++));
		}
	}
	//==============================================================
private:
	AudioInPin  pinInput;
	AudioInPin  pinMin;
	AudioInPin  pinMax;
	AudioOutPin pinOutput;
	//==============================================================
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<MathLimitVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathLimit(DspVolts)" name="Roy Limit(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_limit.html">
  <Audio>
	<Pin name="Input" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Min" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Max" datatype="float" rate="audio" direction="in" default="10"/>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class MathLimitDspType : public Processor {
public:
	//==============================================================
	MathLimitDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = std::max(pinMin, std::min(pinMax, pinInput));
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInput;
	ControlPin<object_t, PinDirection::In>   pinMin;
	ControlPin<object_t, PinDirection::In>   pinMax;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathLimitDspType<float>   MathLimitDspFloat32;
typedef MathLimitDspType<double>  MathLimitDspFloat64;
typedef MathLimitDspType<int32_t> MathLimitDspInt32;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathLimitDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathLimit(DspFloat32)" name="Roy Limit(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_limit.html">
  <Audio>
	<Pin name="Input" datatype="float" direction="in" default="0"/>
	<Pin name="Min" datatype="float" direction="in" default="0"/>
	<Pin name="Max" datatype="float" direction="in" default="10"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<MathLimitDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathLimit(DspFloat64)" name="Roy Limit(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_limit.html">
  <Audio>
	<Pin name="Input" datatype="double" direction="in" default="0"/>
	<Pin name="Min" datatype="double" direction="in" default="0"/>
	<Pin name="Max" datatype="double" direction="in" default="10"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<MathLimitDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathLimit(DspInt32)" name="Roy Limit(Int32)" category="RoyTech Components/Math/Dsp Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_limit.html">
  <Audio>
	<Pin name="Input" datatype="int" direction="in" default="0"/>
	<Pin name="Min" datatype="int" direction="in" default="0"/>
	<Pin name="Max" datatype="int" direction="in" default="10"/>
	<Pin name="Output" datatype="int" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
#include "helpers/GmpiPluginEditor.h"
#include "Extensions/PinCount.h"

using namespace gmpi::editor;
//------------------------------------------------------------------
template<typename object_t>
class MathLimitGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathLimitGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0 || PinIndex == 1 || PinIndex == 2)
			pinOutput = std::max(pinMin.value, std::min(pinMax.value, pinInput.value));
		else if (PinIndex == 3)
			pinInput = std::max(pinMin.value, std::min(pinMax.value, pinOutput.value));

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinInput;
	Pin<object_t>  pinMin;
	Pin<object_t>  pinMax;
	Pin<object_t>  pinOutput;
};
//------------------------------------------------------------------
typedef MathLimitGuiType<float>   MathLimitGuiFloat32;
typedef MathLimitGuiType<double>  MathLimitGuiFloat64;
typedef MathLimitGuiType<int32_t> MathLimitGuiInt32;
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathLimitGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathLimit(GuiFloat32)" name="Roy Limit(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_limit.html">
  <GUI>
	<Pin name="Input" datatype="float" direction="in" default="0"/>
	<Pin name="Min" datatype="float" direction="in" default="0"/>
	<Pin name="Max" datatype="float" direction="in" default="10"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<MathLimitGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathLimit(GuiFloat64)" name="Roy Limit(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_limit.html">
  <GUI>
	<Pin name="Input" datatype="double" direction="in" default="0"/>
	<Pin name="Min" datatype="double" direction="in" default="0"/>
	<Pin name="Max" datatype="double" direction="in" default="10"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r7 = Register<MathLimitGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathLimit(GuiInt32)" name="Roy Limit(Int32)" category="RoyTech Components/Math/Gui Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_limit.html">
  <GUI>
	<Pin name="Input" datatype="int" direction="in" default="0"/>
	<Pin name="Min" datatype="int" direction="in" default="0"/>
	<Pin name="Max" datatype="int" direction="in" default="10"/>
	<Pin name="Output" datatype="int" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================
