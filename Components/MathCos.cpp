//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathCosVolts final : public Processor {
public:
	//==============================================================
	MathCosVolts(void) {
		setSubProcess(&MathCosVolts::subProcess);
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
			output[0] = std::cos(input[0] * ten) * tenth;
			output[1] = std::cos(input[1] * ten) * tenth;
			output[2] = std::cos(input[2] * ten) * tenth;
			output[3] = std::cos(input[3] * ten) * tenth;

			output += 4;
			input += 4;
		}

		while (--remain >= 0) {
			*output++ = std::cos(*input++ * ten) * tenth;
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
	auto r1 = Register<MathCosVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathCos(DspVolts)" name="Roy Cos(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_cos.html">
  <Audio>
	<Pin name="Input" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class MathCosDspType : public Processor {
public:
	//==============================================================
	MathCosDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = std::cos(pinInput);
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInput;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathCosDspType<float>   MathCosDspFloat32;
typedef MathCosDspType<double>  MathCosDspFloat64;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathCosDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathCos(DspFloat32)" name="Roy Cos(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_cos.html">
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
	auto r3 = Register<MathCosDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathCos(DspFloat64)" name="Roy Cos(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_cos.html">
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
class MathCosGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathCosGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0)
			pinOutput = std::cos(pinInput.value);
		else if (PinIndex == 1)
			pinInput = std::acos(pinOutput.value);

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinInput;
	Pin<object_t>  pinOutput;
};
//------------------------------------------------------------------
typedef MathCosGuiType<float>  MathCosGuiFloat32;
typedef MathCosGuiType<double> MathCosGuiFloat64;
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<MathCosGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathCos(GuiFloat32)" name="Roy Cos(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_cos.html">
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
	auto r5 = Register<MathCosGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathCos(GuiFloat64)" name="Roy Cos(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_cos.html">
  <GUI>
	<Pin name="Input" datatype="double" direction="in" default="0"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================
