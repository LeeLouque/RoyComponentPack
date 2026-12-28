//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
#include "Extensions/PinCount.h"
using namespace gmpi;
//==================================================================
class SwitcOutVolts : public Processor {
public:
public:
	//==============================================================
	SwitcOutVolts(void)
		: _autoPinCount(0)
		, pinOutputValues(0)
		, _currentChoice(-1)
		, _setOldChoice(-1)
		, _setDefaults(false)
	{
		setSubProcess(&SwitcOutVolts::subProcess);
	}
	//--------------------------------------------------------------
	~SwitcOutVolts(void) {
		if (pinOutputValues != 0)
			delete[] pinOutputValues;
	}
	//--------------------------------------------------------------
	gmpi::ReturnCode open(api::IUnknown* phost) override {
		if (Processor::open(phost) == ReturnCode::Ok) {
			if (!host.isNull()) {
				synthedit::PinInformation pinInfo(host);

				_autoPinCount = static_cast<int>(pinInfo.pins.size() - _fixedPinCount);

				if (_autoPinCount > 0) {
					pinOutputValues = new AudioOutPin[_autoPinCount];

					for (int i = 0; i < _autoPinCount; i++) {
						init(pinOutputValues[i]);
					}
				}
			}

			return ReturnCode::Ok;
		}

		return ReturnCode::Fail;
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		bool streaming = pinInputValue.isStreaming();
		bool defaultStreaming = pinDefaultValue.isStreaming();

		if (_autoPinCount > 0) {
			if (pinChoice.isUpdated()) {
				const int choice = std::max(0, std::min(_autoPinCount - 1, pinChoice.getValue()));

				if (_currentChoice != choice) {
					_setOldChoice = _currentChoice;
					_currentChoice = choice;
				}
			}

			if (pinDefaultValue.isUpdated() || pinUseDefault.isUpdated()) {
				_setDefaults = true;
			}

			if (_currentChoice >= 0) {
				pinOutputValues[_currentChoice].setStreaming(streaming);
			}

			if (pinUseDefault == false)
				defaultStreaming = false;

			for (int i = 0; i < _autoPinCount; i++) {
				if (_currentChoice != i) {
					pinOutputValues[i].setStreaming(defaultStreaming);
				}
			}
		}
	}
	//--------------------------------------------------------------
	void subProcess(int sampleFrames) {
		const float* input = getBuffer(pinInputValue);

		if (_autoPinCount > 0) {
			if (pinUseDefault == true && (_setDefaults || pinDefaultValue.isStreaming())) {
				_setDefaults = false;
				const float* def = getBuffer(pinDefaultValue);

				for (int i = 0; i < _autoPinCount; i++) {
					if (_currentChoice != i) {
						float* output = getBuffer(pinOutputValues[i]);

						std::memcpy(output, def, sampleFrames * sizeof(float));
					}
				}
			}
			else if (_setOldChoice >= 0 && pinUseDefault == true) {
				const float* def = getBuffer(pinDefaultValue);
				float* output = getBuffer(pinOutputValues[_setOldChoice]);

				std::memcpy(output, def, sampleFrames * sizeof(float));
				_setOldChoice = -1;
			}

			if (_currentChoice >= 0) {
				float* output = getBuffer(pinOutputValues[_currentChoice]);

				std::memcpy(output, input, sampleFrames * sizeof(float));
			}
		}
	}
	//==============================================================
private:
	IntInPin         pinChoice;
	AudioInPin       pinInputValue;
	BoolInPin        pinUseDefault;
	AudioInPin       pinDefaultValue;
	AudioOutPin*     pinOutputValues;

	int              _autoPinCount;
	static const int _fixedPinCount = 4;
	int              _currentChoice;
	int              _setOldChoice;
	bool             _setDefaults;
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<SwitcOutVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(DspVolts)" name="Roy Switch Out(Volts)" category="RoyTech Components/Switches/Dsp Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="float" rate="audio" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="float" rate="audio" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<SwitcOutVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOutL(DspVolts)" name="Roy Switch Out(Volts)" category="RoyTech Components/Switches/Dsp List Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Input" datatype="float" rate="audio" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="float" rate="audio" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class SwitchOutDspType : public Processor {
public:
	//==============================================================
	SwitchOutDspType(void)
		: _autoPinCount(0)
		, pinOutputValues(0)
		, _currentChoice(-1)
	{}
	//--------------------------------------------------------------
	~SwitchOutDspType(void) {
		if (pinOutputValues != 0)
			delete[] pinOutputValues;
	}
	//--------------------------------------------------------------
	gmpi::ReturnCode open(api::IUnknown* phost) override {
		if (Processor::open(phost) == ReturnCode::Ok) {
			if (!host.isNull()) {
				synthedit::PinInformation pinInfo(host);

				_autoPinCount = static_cast<int>(pinInfo.pins.size() - _fixedPinCount);

				if (_autoPinCount > 0) {
					pinOutputValues = new PinOutType[_autoPinCount];

					for (int i = 0; i < _autoPinCount; i++) {
						init(pinOutputValues[i]);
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
			if (pinUseDefault == true && (pinDefaultValue.isUpdated() || pinUseDefault.isUpdated())) {
				const object_t defaultValue = pinDefaultValue;
				for (int i = 0; i < _autoPinCount; i++) {
					if (_currentChoice != i) {
						pinOutputValues[i] = defaultValue;
					}
				}
			}

			if (pinInputValue.isUpdated() || pinChoice.isUpdated()) {
				const object_t value = pinInputValue.getValue();
				const int choice = std::max(0, std::min(_autoPinCount - 1, pinChoice.getValue()));

				if (pinChoice.isUpdated() && pinUseDefault == true &&
					(_currentChoice >= 0 && _currentChoice < _autoPinCount)) {
					const object_t defaultValue = pinDefaultValue;
					pinOutputValues[_currentChoice] = defaultValue;
				}

				pinOutputValues[choice] = value;
				_currentChoice = choice;
			}
		}
	}
	//==============================================================
private:
	typedef ControlPin<object_t, PinDirection::In> PinInType;
	typedef ControlPin<object_t, PinDirection::Out> PinOutType;

	IntInPin         pinChoice;
	PinInType        pinInputValue;
	BoolInPin        pinUseDefault;
	PinInType        pinDefaultValue;
	PinOutType*      pinOutputValues;

	int              _autoPinCount;
	static const int _fixedPinCount = 4;
	int              _currentChoice;
};
//==================================================================
typedef SwitchOutDspType<float>        SwitchOutDspFloat32;
typedef SwitchOutDspType<double>       SwitchOutDspFloat64;
typedef SwitchOutDspType<int32_t>      SwitchOutDspInt32;
typedef SwitchOutDspType<bool>         SwitchOutDspBool;
typedef SwitchOutDspType<std::string>  SwitchOutDspString;
typedef SwitchOutDspType<Blob>         SwitchOutDspBlob;
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<SwitchOutDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(DspFloat32)" name="Roy Switch Out(Float32)" category="RoyTech Components/Switches/Dsp Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="float" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="float" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="float" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<SwitchOutDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOutL(DspFloat32) List" name="Roy Switch Out(Float32)" category="RoyTech Components/Switches/Dsp List Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Input" datatype="float" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="float" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="float" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<SwitchOutDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(DspFloat64)" name="Roy Switch Out(Float64)" category="RoyTech Components/Switches/Dsp Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="double" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="double" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="double" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<SwitchOutDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOutL(DspFloat64)" name="Roy Switch Out(Float64)" category="RoyTech Components/Switches/Dsp List Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Input" datatype="double" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="double" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="double" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r7 = Register<SwitchOutDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(DspInt32)" name="Roy Switch Out(Int32)" category="RoyTech Components/Switches/Dsp Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="int" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="int" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r8 = Register<SwitchOutDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOutL(DspInt32)" name="Roy Switch Out(Int32)" category="RoyTech Components/Switches/Dsp List Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Input" datatype="int" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="int" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r9 = Register<SwitchOutDspBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(DspBool)" name="Roy Switch Out(Bool)" category="RoyTech Components/Switches/Dsp Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="bool" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="bool" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="bool" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r10 = Register<SwitchOutDspBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOutL(DspBool)" name="Roy Switch Out(Bool)" category="RoyTech Components/Switches/Dsp List Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Input" datatype="bool" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="bool" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="bool" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r11 = Register<SwitchOutDspString>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(DspString)" name="Roy Switch Out(String)" category="RoyTech Components/Switches/Dsp Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="string" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="string" direction="in" default=""/>
	<Pin name="Spare Output" datatype="string" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r12 = Register<SwitchOutDspString>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOutL(DspString)" name="Roy Switch Out(String)" category="RoyTech Components/Switches/Dsp List Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Input" datatype="string" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="string" direction="in" default=""/>
	<Pin name="Spare Output" datatype="string" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r13 = Register<SwitchOutDspBlob>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(DspBlob)" name="Roy Switch Out(Blob)" category="RoyTech Components/Switches/Dsp Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="blob" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="blob" direction="in" default=""/>
	<Pin name="Spare Output" datatype="blob" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r14 = Register<SwitchOutDspBlob>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOutL(DspBlob)" name="Roy Switch Out(Blob)" category="RoyTech Components/Switches/Dsp List Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <Audio>
	<Pin name="Choice" datatype="enum" direction="in" default="0" metadata="{AUTO}"/>
	<Pin name="Input" datatype="blob" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="blob" direction="in" default=""/>
	<Pin name="Spare Output" datatype="blob" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
