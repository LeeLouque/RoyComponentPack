//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathDivideVolts final : public Processor {
public:
	//==============================================================
	MathDivideVolts(void) {
		setSubProcess(&MathDivideVolts::subProcess);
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
		const float ten = 10.0f;
		float value;

		while (--count >= 0) {
			value = inputA[0];
			value /= inputB[0] * ten;
			output[0] = value;

			value = inputA[1];
			value /= inputB[1] * ten;
			output[1] = value;

			value = inputA[2];
			value /= inputB[2] * ten;
			output[2] = value;

			value = inputA[3];
			value /= inputB[3] * ten;
			output[3] = value;

			output += 4;
			inputA += 4;
			inputB += 4;
		}

		while (--remain >= 0) {
			value = *inputA;
			value /= *inputB * ten;
			*output = value;

			++inputA;
			++inputB;
			++output;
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
	auto r1 = Register<MathDivideVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathDivide(DspVolts)" name="Roy Divide(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_divide.html">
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
class MathDivideDspType : public Processor {
public:
	//==============================================================
	MathDivideDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		object_t result = 0;
		object_t val2 = pinInputB;
		if (val2 == 0)
			result = 0;
		else
			result = pinInputA / val2;

		pinOutput = result;
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInputA;
	ControlPin<object_t, PinDirection::In>   pinInputB;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathDivideDspType<float>   MathDivideDspFloat32;
typedef MathDivideDspType<double>  MathDivideDspFloat64;
typedef MathDivideDspType<int32_t> MathDivideDspInt32;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathDivideDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathDivide(DspFloat32)" name="Roy Divide(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_divide.html">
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
	auto r3 = Register<MathDivideDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathDivide(DspFloat64)" name="Roy Divide(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_divide.html">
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
	auto r4 = Register<MathDivideDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathDivide(DspInt32)" name="Roy Divide(Int32)" category="RoyTech Components/Math/Dsp Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_divide.html">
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
class MathDivideGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathDivideGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0 || PinIndex == 1) {
			object_t result = 0;
			object_t val1 = pinInputA.value;
			object_t val2 = pinInputB.value;

			if (val2 == 0)
				result = 0;
			else
				result = val1 / val2;

			pinOutput = result;
		}
		else if (PinIndex == 2) {
			pinInputA = pinOutput.value * pinInputB.value;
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
typedef MathDivideGuiType<float>   MathDivideGuiFloat32;
typedef MathDivideGuiType<double>  MathDivideGuiFloat64;
typedef MathDivideGuiType<int32_t> MathDivideGuiInt32;
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathDivideGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathDivide(GuiFloat32)" name="Roy Divide(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_divide.html">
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
	auto r6 = Register<MathDivideGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathDivide(GuiFloat64)" name="Roy Divide(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_divide.html">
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
	auto r7 = Register<MathDivideGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathDivide(GuiInt32)" name="Roy Divide(Int32)" category="RoyTech Components/Math/Gui Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_divide.html">
  <GUI>
	<Pin name="InputA" datatype="int" direction="in"/>
	<Pin name="InputB" datatype="int" direction="in"/>
	<Pin name="Output" datatype="int" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================