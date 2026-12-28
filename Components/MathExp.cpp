//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathExpVolts final : public Processor {
public:
	//==============================================================
	MathExpVolts(void) {
		setSubProcess(&MathExpVolts::subProcess);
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
			output[0] = std::exp(input[0] * ten) * tenth;
			output[1] = std::exp(input[1] * ten) * tenth;
			output[2] = std::exp(input[2] * ten) * tenth;
			output[3] = std::exp(input[3] * ten) * tenth;

			output += 4;
			input += 4;
		}

		while (--remain >= 0) {
			*output++ = std::exp(*input++ * ten) * tenth;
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
	auto r1 = Register<MathExpVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathExp(DspVolts)" name="Roy Exp(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_exp.html">
  <Audio>
	<Pin name="Input" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class MathExpDspType : public Processor {
public:
	//==============================================================
	MathExpDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = std::exp(pinInput);
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInput;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathExpDspType<float>   MathExpDspFloat32;
typedef MathExpDspType<double>  MathExpDspFloat64;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathExpDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathExp(DspFloat32)" name="Roy Exp(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_exp.html">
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
	auto r3 = Register<MathExpDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathExp(DspFloat64)" name="Roy Exp(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_exp.html">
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
class MathExpGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathExpGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0)
			pinOutput = std::exp(pinInput.value);
		else if (PinIndex == 1)
			pinInput = std::log(pinOutput.value);

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinInput;
	Pin<object_t>  pinOutput;
};
//------------------------------------------------------------------
typedef MathExpGuiType<float>  MathExpGuiFloat32;
typedef MathExpGuiType<double> MathExpGuiFloat64;
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<MathExpGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathExp(GuiFloat32)" name="Roy Exp(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_exp.html">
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
	auto r5 = Register<MathExpGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathExp(GuiFloat64)" name="Roy Exp(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_exp.html">
  <GUI>
	<Pin name="Input" datatype="double" direction="in" default="0"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================
