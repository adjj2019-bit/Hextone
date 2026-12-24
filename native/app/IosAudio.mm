// iPhone audio routing: prefer the USB audio input (the amp or interface on the USB-C port) over the built-in or Bluetooth mic.
#import <AVFoundation/AVFoundation.h>
#include <string>

static std::string toStd (NSString* s)
{
    const char* c = (s != nil) ? [s UTF8String] : nullptr;
    return c != nullptr ? std::string (c) : std::string();
}

std::string hxPreferUsbInput()
{
    @autoreleasepool
    {
        AVAudioSession* session = [AVAudioSession sharedInstance];

        for (AVAudioSessionPortDescription* p in session.currentRoute.inputs)
            if ([p.portType isEqualToString: AVAudioSessionPortUSBAudio])
                return toStd (p.portName);

        for (AVAudioSessionPortDescription* p in session.availableInputs)
        {
            if ([p.portType isEqualToString: AVAudioSessionPortUSBAudio])
            {
                NSError* error = nil;
                [session setPreferredInput: p error: &error];
                return toStd (p.portName);
            }
        }

        return {};
    }
}

std::string hxRouteInputName()
{
    @autoreleasepool
    {
        AVAudioSessionPortDescription* p = [AVAudioSession sharedInstance].currentRoute.inputs.firstObject;
        return p != nil ? toStd (p.portName) : std::string ("No input");
    }
}

std::string hxRouteOutputName()
{
    @autoreleasepool
    {
        AVAudioSessionPortDescription* p = [AVAudioSession sharedInstance].currentRoute.outputs.firstObject;
        return p != nil ? toStd (p.portName) : std::string ("No output");
    }
}
