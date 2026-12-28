//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
#include "Extensions/PinCount.h"
using namespace gmpi;
//==================================================================
class SwitchInVolts : public Processor {
public:
	//==============================================================
	SwitchInVolts(void)
		: _autoPinCount(0)
		, pinInputValues(0)
		, _currentChoice(-1)
	{
		setSubProcess(&SwitchInVolts::subProcess);
	}
	//--------------------------------------------------------------
	~SwitchInVolts(void) {
		if (pinInputValues != 0)
			delete[] pinInputValues;
	}
	//--------------------------------------------------------------
	gmpi::ReturnCode open(api::IUnknown* phost) override {
		if (Processor::open(phost) == ReturnCode::Ok) {
			if (!host.isNull()) {
				synthedit::PinInformation pinInfo(host);

				_autoPinCount = static_cast<int>(pinInfo.pins.size() - _fixedPinCount);

				if (_autoPinCount > 0) {
					pinInputValues = new AudioInPin[_autoPinCount];

					for (int i = 0; i < _autoPinCount; i++) {
						init(pinInputValues[i]);
					}
				}
			}

			return ReturnCode::Ok;
		}

		return ReturnCode::Fail;
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		bool streaming = false;

		if (_autoPinCount > 0) {
			if (pinChoice.isUpdated()) {
				_currentChoice = std::max(0, std::min(_autoPinCount - 1, pinChoice.getValue()));
			}

			if (_currentChoice >= 0 && _currentChoice < _autoPinCount) {
				streaming = pinInputValues[_currentChoice].isStreaming();
			}
		}

		pinOutputValue.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcess(int sampleFrames) {
		float* output = getBuffer(pinOutputValue);

		if (_autoPinCount > 0 && _currentChoice >= 0 && _currentChoice < _autoPinCount) {
			const float* input = getBuffer(pinInputValues[_currentChoice]);

			std::memcpy(output, input, sampleFrames * sizeof(float));
		}
		else {
			std::memset(output, 0, sampleFrames * sizeof(float));
		}
	}
	//==============================================================
private:
	AudioOutPin      pinOutputValue;
	IntInPin         pinChoice;
	AudioInPin*      pinInputValues;

	int              _autoPinCount;
	static const int _fixedPinCount = 2;
	int              _currentChoice;
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<SwitchInVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(DspVolts)" name="Roy Switch In(Volts)" category="RoyTech Components/Switches/Dsp Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="float" rate="audio" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<SwitchInVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchInL(DspVolts)" name="Roy Switch In(Volts)" category="RoyTech Components/Switches/Dsp List Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Spare Input" datatype="float" rate="audio" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class SwitchInDspType : public Processor {
public:
	//==============================================================
	SwitchInDspType(void)
		: _autoPinCount(0)
		, pinInputValues(0)
		, _currentChoice(-1)
	{}
	//--------------------------------------------------------------
	~SwitchInDspType(void) {
		if (pinInputValues != 0)
			delete[] pinInputValues;
	}
	//--------------------------------------------------------------
	gmpi::ReturnCode open(api::IUnknown* phost) override {
		if (Processor::open(phost) == ReturnCode::Ok) {
			if (!host.isNull()) {
				synthedit::PinInformation pinInfo(host);

				_autoPinCount = static_cast<int>(pinInfo.pins.size() - _fixedPinCount);

				if (_autoPinCount > 0) {
					pinInputValues = new PinInType[_autoPinCount];

					for (int i = 0; i < _autoPinCount; i++) {
						init(pinInputValues[i]);
					}
				}
			}

			return ReturnCode::Ok;
		}

		return ReturnCode::Fail;
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		if (_autoPinCount > 0) {
			for (int i = 0; i < _autoPinCount; i++) {
				if (pinInputValues[i].isUpdated() && _currentChoice == i) {
					pinOutputValue = pinInputValues[i];
					break;
				}
			}

			if (pinChoice.isUpdated()) {
				const int choice = std::max(0, std::min(_autoPinCount - 1, pinChoice.getValue()));

				_currentChoice = choice;
				pinOutputValue = pinInputValues[choice];
			}
		}
	}
	//==============================================================
private:
	typedef ControlPin<object_t, PinDirection::In> PinInType;
	typedef ControlPin<object_t, PinDirection::Out> PinOutType;

	PinOutType       pinOutputValue;
	IntInPin         pinChoice;
	PinInType*       pinInputValues;

	int              _autoPinCount;
	static const int _fixedPinCount = 2;
	int              _currentChoice;
};
//==================================================================
typedef SwitchInDspType<float>        SwitchInDspFloat32;
typedef SwitchInDspType<double>       SwitchInDspFloat64;
typedef SwitchInDspType<int32_t>      SwitchInDspInt32;
typedef SwitchInDspType<bool>         SwitchInDspBool;
typedef SwitchInDspType<std::string>  SwitchInDspString;
typedef SwitchInDspType<Blob>         SwitchInDspBlob;
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<SwitchInDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(DspFloat32)" name="Roy Switch In(Float32)" category="RoyTech Components/Switches/Dsp Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="float" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="float" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<SwitchInDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchInL(DspFloat32)" name="Roy Switch In(Float32)" category="RoyTech Components/Switches/Dsp List Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="float" direction="out"/>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Spare Input" datatype="float" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<SwitchInDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(DspFloat64)" name="Roy Switch In(Float64)" category="RoyTech Components/Switches/Dsp Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="double" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="double" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<SwitchInDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchInL(DspFloat64)" name="Roy Switch In(Float64)" category="RoyTech Components/Switches/Dsp List Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="double" direction="out"/>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Spare Input" datatype="double" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r7 = Register<SwitchInDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(DspInt32)" name="Roy Switch In(Int32)" category="RoyTech Components/Switches/Dsp Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="int" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="int" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r8 = Register<SwitchInDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchInL(DspInt32)" name="Roy Switch In(Int32)" category="RoyTech Components/Switches/Dsp List Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="int" direction="out"/>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Spare Input" datatype="int" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r9 = Register<SwitchInDspBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(DspBool)" name="Roy Switch In(Bool)" category="RoyTech Components/Switches/Dsp Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="bool" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="bool" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r10 = Register<SwitchInDspBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchInL(DspBool)" name="Roy Switch In(Bool)" category="RoyTech Components/Switches/Dsp List Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="bool" direction="out"/>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Spare Input" datatype="bool" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r11 = Register<SwitchInDspString>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(DspString)" name="Roy Switch In(String)" category="RoyTech Components/Switches/Dsp Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="string" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="string" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r12 = Register<SwitchInDspString>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchInL(DspString)" name="Roy Switch In(String)" category="RoyTech Components/Switches/Dsp List Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="string" direction="out"/>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Spare Input" datatype="string" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r13 = Register<SwitchInDspBlob>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(DspBlob)" name="Roy Switch In(Blob)" category="RoyTech Components/Switches/Dsp Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="blob" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="blob" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r14 = Register<SwitchInDspBlob>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchInL(DspBlob)" name="Roy Switch In(Blob)" category="RoyTech Components/Switches/Dsp List Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <Audio>
	<Pin name="Output" datatype="blob" direction="out"/>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Spare Input" datatype="blob" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
