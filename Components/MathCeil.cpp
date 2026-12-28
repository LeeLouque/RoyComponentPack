//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathCeilVolts final : public Processor {
public:
	//==============================================================
	MathCeilVolts(void) {
		setSubProcess(&MathCeilVolts::subProcess);
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		const bool streaming = pinInput.isStreaming();

		pinOutput.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcess(int sampleFrames) {
		const float* input = getBuffer(pinInput);
		float* __restrict output = getBuffer(pinOutput);
		const float ten = 10.0f;
		const float tenth = 0.1f;
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			output[0] = std::ceil(input[0] * ten) * tenth;
			output[1] = std::ceil(input[1] * ten) * tenth;
			output[2] = std::ceil(input[2] * ten) * tenth;
			output[3] = std::ceil(input[3] * ten) * tenth;

			output += 4;
			input += 4;
		}

		while (--remain >= 0) {
			*output++ = std::ceil(*input++ * ten) * tenth;
		}
	}
	//==============================================================
private:
	AudioInPin  pinInput;
	AudioOutPin pinOutput;
	//==============================================================
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<MathCeilVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathCeil(DspVolts)" name="Roy Ceil(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_ceil.html">
  <Audio>
	<Pin name="Input" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class MathCeilDspType : public Processor {
public:
	//==============================================================
	MathCeilDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = std::ceil(pinInput);
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInput;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathCeilDspType<float>   MathCeilDspFloat32;
typedef MathCeilDspType<double>  MathCeilDspFloat64;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathCeilDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathCeil(DspFloat32)" name="Roy Ceil(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_ceil.html">
  <Audio>
	<Pin name="Input" datatype="float" direction="in" default="0"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<MathCeilDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathCeil(DspFloat64)" name="Roy Ceil(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_ceil.html">
  <Audio>
	<Pin name="Input" datatype="double" direction="in" default="0"/>
	<Pin name="Output" datatype="double" direction="out"/>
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
class MathCeilGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathCeilGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0)
			pinOutput = std::ceil(pinInput.value);
		else if (PinIndex == 1)
			pinInput = std::ceil(pinOutput.value);

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinInput;
	Pin<object_t>  pinOutput;
};
//------------------------------------------------------------------
typedef MathCeilGuiType<float>  MathCeilGuiFloat32;
typedef MathCeilGuiType<double> MathCeilGuiFloat64;
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<MathCeilGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathCeil(GuiFloat32)" name="Roy Ceil(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_ceil.html">
  <GUI>
	<Pin name="Input" datatype="float" direction="in" default="0"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathCeilGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathCeil(GuiFloat64)" name="Roy Ceil(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_ceil.html">
  <GUI>
	<Pin name="Input" datatype="double" direction="in" default="0"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================
