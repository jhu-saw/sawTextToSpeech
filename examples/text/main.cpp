/* -*- Mode: C++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*-    */
/* ex: set filetype=cpp softtabstop=4 shiftwidth=4 tabstop=4 cindent expandtab: */
/*

  Author(s):  Anton Deguet
  Created on: 2013-05-15

  (C) Copyright 2013-2026 Johns Hopkins University (JHU), All Rights Reserved.

--- begin cisst license - do not edit ---

This software is provided "as is" under an open source license, with
no warranty.  The complete license can be found in license.txt and
http://www.cisst.org/cisst/license.txt.

--- end cisst license ---

*/

#include <cisstCommon/cmnUnits.h>
#include <cisstOSAbstraction/osaSleep.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <sawTextToSpeech/mtsTextToSpeech.h>
#include <iostream>
#include <stdexcept>

class TextInput : public mtsComponent {
public:
    TextInput(void) : mtsComponent("TextInput") {
        AddInterfaceProvided("Text")->AddEventWrite(mText, "Text", std::string());
    }

    void Send(const std::string & text) {
        mText(text);
    }

private:
    mtsFunctionWrite mText;
};

int main(int argc, char ** argv) {
    if (argc != 1) {
        const bool help = argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h");
        auto & output = help ? std::cout : std::cerr;
        output << "Usage: " << argv[0] << "\n"
               << "Enter a line of text to speak it. /quit or EOF exits.\n";
        return help ? 0 : 1;
    }
    cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskDefaultLog(CMN_LOG_ALLOW_ALL);
    cmnLogger::AddChannel(std::cerr, CMN_LOG_ALLOW_ERRORS_AND_WARNINGS);

    TextInput input;
    mtsTextToSpeech textToSpeech;
    textToSpeech.AddInterfaceRequiredForEventString("Text", "Text");
    auto * manager = mtsManagerLocal::GetInstance();
    int result = 0;
    bool speechAdded = false;
    try {
        speechAdded = manager->AddComponent(&textToSpeech);
        if (!speechAdded || !manager->AddComponent(&input)) {
            throw std::runtime_error("Failed to add example components");
        }
        if (!manager->Connect(textToSpeech.GetName(), "Text", input.GetName(), "Text")) {
            throw std::runtime_error("Failed to connect text input to speech");
        }
        if (!manager->CreateAllAndWait(2.0 * cmn_s) || !manager->StartAllAndWait(2.0 * cmn_s)) {
            throw std::runtime_error("Failed to start example components");
        }
        std::cout << "Enter a line of text to speak it. /quit or EOF exits.\n";
        std::string text;
        for (;;) {
            std::cout << "> " << std::flush;
            if (!std::getline(std::cin, text) || text == "/quit") {
                break;
            }
            if (!text.empty()) {
                input.Send(text);
            }
        }
        if (std::cin.bad()) {
            throw std::runtime_error("Failed to read standard input");
        }
    } catch (const std::exception & error) {
        std::cerr << error.what() << '\n';
        result = 1;
    }
    manager->KillAll();
    // Let the speech task finish queued lines before destroying the components.
    if (speechAdded) {
        while (textToSpeech.GetState() != mtsComponentState::FINISHED) {
            osaSleep(10.0 * cmn_ms);
        }
    }
    manager->WaitForStateAll(mtsComponentState::FINISHED, 2.0 * cmn_s);
    manager->Cleanup();
    manager->RemoveComponent(textToSpeech.GetName());
    manager->RemoveComponent(input.GetName());
    return result;
}
