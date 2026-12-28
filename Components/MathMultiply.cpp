//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathMultiplyVolts final : public Processor {
public:
	//==============================================================
	MathMultiplyVolts(void) {
		setSubProcess(&MathMultiplyVolts::subProcess);
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		const bool streaming = pinInputA.isStreaming() || pinInputB.isStreaming();

		pinOutput.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcess(int sampleFrames) {
		const float *inputA = getBuffer(pinInputA);
		const float *inputB = getBuffer(pinInputB);
		float* __restrict output = getBuffer(pinOutput);
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;
		const float ten = 10.0f;

		while (--count >= 0) {
			output[0] = ten * inputA[0] * inputB[0];
			output[1] = ten * inputA[1] * inputB[1];
			output[2] = ten * inputA[2] * inputB[2];
			output[3] = ten * inputA[3] * inputB[3];

			output += 4;
			inputA += 4;
			inputB += 4;
		}

		while (--remain >= 0) {
			*output++ = ten * *inputA++ * *inputB++;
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
	auto r1 = Register<MathMultiplyVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMultiply(DspVolts)" name="Roy Multiply(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_multiply.html">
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
class MathMultiplyDspType : public Processor {
public:
	//==============================================================
	MathMultiplyDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = pinInputA * pinInputB;
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInputA;
	ControlPin<object_t, PinDirection::In>   pinInputB;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathMultiplyDspType<float>   MathMultiplyDspFloat32;
typedef MathMultiplyDspType<double>  MathMultiplyDspFloat64;
typedef MathMultiplyDspType<int32_t> MathMultiplyDspInt32;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathMultiplyDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMultiply(DspFloat32)" name="Roy Multiply(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_multiply.html">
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
	auto r3 = Register<MathMultiplyDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMultiply(DspFloat64)" name="Roy Multiply(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_multiply.html">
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
	auto r4 = Register<MathMultiplyDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMultiply(DspInt32)" name="Roy Multiply(Int32)" category="RoyTech Components/Math/Dsp Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_multiply.html">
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
class MathMultiplyGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathMultiplyGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0 || PinIndex == 1)
			pinOutput = pinInputA.value * pinInputB.value;
		else if (PinIndex == 2) {
			object_t result = 0;
			object_t val1 = pinOutput.value;
			object_t val2 = pinInputB.value;
			if (val2 == 0)
				result = 0;
			else
				result = val1 / val2;

			pinInputA = result;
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
typedef MathMultiplyGuiType<float>   MathMultiplyGuiFloat32;
typedef MathMultiplyGuiType<double>  MathMultiplyGuiFloat64;
typedef MathMultiplyGuiType<int32_t> MathMultiplyGuiInt32;
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathMultiplyGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMultiply(GuiFloat32)" name="Roy Multiply(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_multiply.html">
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
	auto r6 = Register<MathMultiplyGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMultiply(GuiFloat64)" name="Roy Multiply(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_multiply.html">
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
	auto r7 = Register<MathMultiplyGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMultiply(GuiInt32)" name="Roy Multiply(Int32)" category="RoyTech Components/Math/Gui Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_multiply.html">
  <GUI>
	<Pin name="InputA" datatype="int" direction="in"/>
	<Pin name="InputB" datatype="int" direction="in"/>
	<Pin name="Output" datatype="int" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================
