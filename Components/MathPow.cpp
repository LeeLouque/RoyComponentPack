//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathPowVolts final : public Processor {
public:
	//==============================================================
	MathPowVolts(void) {
		setSubProcess(&MathPowVolts::subProcess);
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		const bool streaming = pinInputX.isStreaming() ||
			                   pinInputY.isStreaming();

		pinOutput.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcess(int sampleFrames) {
		const float* inputX = getBuffer(pinInputX);
		const float* inputY = getBuffer(pinInputY);
		float* __restrict output = getBuffer(pinOutput);
		const float ten = 10.0f;
		const float tenth = 0.1f;
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			output[0] = std::pow(inputX[0] * ten, inputY[0] * ten) * tenth;
			output[1] = std::pow(inputX[1] * ten, inputY[1] * ten) * tenth;
			output[2] = std::pow(inputX[2] * ten, inputY[2] * ten) * tenth;
			output[3] = std::pow(inputX[3] * ten, inputY[3] * ten) * tenth;

			output += 4;
			inputX += 4;
			inputY += 4;
		}

		while (--remain >= 0) {
			*output++ = std::pow(*inputX++ * ten, *inputY++ * ten) * tenth;
		}
	}
	//==============================================================
private:
	AudioInPin  pinInputX;
	AudioInPin  pinInputY;
	AudioOutPin pinOutput;
	//==============================================================
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<MathPowVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathPow(DspVolts)" name="Roy Pow(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_pow.html">
  <Audio>
	<Pin name="InputX" datatype="float" rate="audio" direction="in" default="0.2"/>
	<Pin name="InputY" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class MathPowDspType : public Processor {
public:
	//==============================================================
	MathPowDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = std::pow(pinInputX, pinInputY);
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInputX;
	ControlPin<object_t, PinDirection::In>   pinInputY;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathPowDspType<float>   MathPowDspFloat32;
typedef MathPowDspType<double>  MathPowDspFloat64;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathPowDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathPow(DspFloat32)" name="Roy Pow(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_pow.html">
  <Audio>
	<Pin name="InputX" datatype="float" direction="in" default="2"/>
	<Pin name="InputY" datatype="float" direction="in" default="0"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<MathPowDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathPow(DspFloat64)" name="Roy Pow(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_pow.html">
  <Audio>
	<Pin name="InputX" datatype="double" direction="in" default="2"/>
	<Pin name="InputY" datatype="double" direction="in" default="0"/>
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
class MathPowGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathPowGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0 || PinIndex == 1)
			pinOutput = std::pow(pinInputX.value, pinInputY.value);
		else if (PinIndex == 2)
			pinInputY = std::log(pinOutput.value) / std::log(pinInputX.value);

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinInputX;
	Pin<object_t>  pinInputY;
	Pin<object_t>  pinOutput;
};
//------------------------------------------------------------------
typedef MathPowGuiType<float>   MathPowGuiFloat32;
typedef MathPowGuiType<double>  MathPowGuiFloat64;
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<MathPowGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathPow(GuiFloat32)" name="Roy Pow(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_pow.html">
  <GUI>
	<Pin name="InputX" datatype="float" direction="in" default="2"/>
	<Pin name="InputY" datatype="float" direction="in" default="0"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathPowGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathPow(GuiFloat64)" name="Roy Pow(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_pow.html">
  <GUI>
	<Pin name="InputX" datatype="double" direction="in" default="2"/>
	<Pin name="InputY" datatype="double" direction="in" default="0"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================
