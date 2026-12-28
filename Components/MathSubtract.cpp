//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathSubtractVolts final : public Processor {
public:
	//==============================================================
	MathSubtractVolts(void) {
		setSubProcess(&MathSubtractVolts::subProcess);
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		const bool streaming = pinInputA.isStreaming() || pinInputB.isStreaming();

		pinOutput.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcess(int sampleFrames) {
		const float* inputA = getBuffer(pinInputA);
		const float* inputB = getBuffer(pinInputB);
		float* __restrict output = getBuffer(pinOutput);
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			output[0] = inputA[0] - inputB[0];
			output[1] = inputA[1] - inputB[1];
			output[2] = inputA[2] - inputB[2];
			output[3] = inputA[3] - inputB[3];

			output += 4;
			inputA += 4;
			inputB += 4;
		}

		while (--remain >= 0) {
			*output++ = *inputA++ - *inputB++;
		}
	}
	//==============================================================
private:
	AudioInPin  pinInputA;
	AudioInPin  pinInputB;
	AudioOutPin pinOutput;
	//==============================================================
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<MathSubtractVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathSubtract(DspVolts)" name="Roy Subtract(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_subtract.html">
  <Audio>
	<Pin name="InputA" datatype="float" rate="audio" direction="in"/>
	<Pin name="InputB" datatype="float" rate="audio" direction="in"/>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class MathSubtractDspType : public Processor {
public:
	//==============================================================
	MathSubtractDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = pinInputA - pinInputB;
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInputA;
	ControlPin<object_t, PinDirection::In>   pinInputB;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathSubtractDspType<float>   MathSubtractDspFloat32;
typedef MathSubtractDspType<double>  MathSubtractDspFloat64;
typedef MathSubtractDspType<int32_t> MathSubtractDspInt32;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathSubtractDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathSubtract(DspFloat32)" name="Roy Subtract(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_subtract.html">
  <Audio>
	<Pin name="InputA" datatype="float" direction="in"/>
	<Pin name="InputB" datatype="float" direction="in"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<MathSubtractDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathSubtract(DspFloa64)" name="Roy Subtract(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_subtract.html">
  <Audio>
	<Pin name="InputA" datatype="double" direction="in"/>
	<Pin name="InputB" datatype="double" direction="in"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<MathSubtractDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathSubtract(DspInt32)" name="Roy Subtract(Int32)" category="RoyTech Components/Math/Dsp Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_subtract.html">
  <Audio>
	<Pin name="InputA" datatype="int" direction="in"/>
	<Pin name="InputB" datatype="int" direction="in"/>
	<Pin name="Output" datatype="int" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
#include "helpers/GmpiPluginEditor.h"

using namespace gmpi::editor;
//------------------------------------------------------------------
template<typename object_t>
class MathSubtractGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathSubtractGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0 || PinIndex == 1)
			pinOutput = pinInputA.value - pinInputB.value;
		else if (PinIndex == 2) {
			pinInputA = pinOutput.value + pinInputB.value;
		}

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinInputA;
	Pin<object_t>  pinInputB;
	Pin<object_t>  pinOutput;
};
//------------------------------------------------------------------
typedef MathSubtractGuiType<float>   MathSubtractGuiFloat32;
typedef MathSubtractGuiType<double>  MathSubtractGuiFloat64;
typedef MathSubtractGuiType<int32_t> MathSubtractGuiInt32;
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathSubtractGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathSubtract(GuiFloat32)" name="Roy Subtract(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_subtract.html">
  <GUI>
	<Pin name="InputA" datatype="float" direction="in"/>
	<Pin name="InputB" datatype="float" direction="in"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<MathSubtractGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathSubtract(GuiFloat64)" name="Roy Subtract(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_subtract.html">
  <GUI>
	<Pin name="InputA" datatype="double" direction="in"/>
	<Pin name="InputB" datatype="double" direction="in"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r7 = Register<MathSubtractGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathSubtract(GuiInt32)" name="Roy Subtract(Int32)" category="RoyTech Components/Math/Gui Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_subtract.html">
  <GUI>
	<Pin name="InputA" datatype="int" direction="in"/>
	<Pin name="InputB" datatype="int" direction="in"/>
	<Pin name="Output" datatype="int" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================
