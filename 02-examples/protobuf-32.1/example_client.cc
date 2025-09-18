#include <iostream>
#include <fstream>
#include <string>

#include "example.pb.h"
#include "advanced_example.pb.h"
#include "google/protobuf/timestamp.pb.h"
#include "google/protobuf/duration.pb.h"
#include "google/protobuf/any.pb.h"
#include "google/protobuf/util/time_util.h"

using namespace std;
using google::protobuf::util::TimeUtil;

// Demonstrates basic protobuf usage
void demonstrate_basic_usage() {
    cout << "=== Basic Protobuf Example ===" << endl;

    // Create a new person
    example::Person person;
    person.set_name("John Doe");
    person.set_id(1234);
    person.set_email("john.doe@example.com");

    // Add phone numbers
    example::Person::PhoneNumber* phone1 = person.add_phones();
    phone1->set_number("555-1234");
    phone1->set_type(example::Person::MOBILE);

    example::Person::PhoneNumber* phone2 = person.add_phones();
    phone2->set_number("555-5678");
    phone2->set_type(example::Person::WORK);

    // Create address book and add person
    example::AddressBook address_book;
    example::Person* book_person = address_book.add_people();
    *book_person = person;

    // Display the data
    cout << "Address Book contains:" << endl;
    for (const auto& p : address_book.people()) {
        cout << "  Name: " << p.name() << endl;
        cout << "  ID: " << p.id() << endl;
        cout << "  Email: " << p.email() << endl;
        cout << "  Phones:" << endl;
        for (const auto& phone : p.phones()) {
            cout << "    " << phone.number() << " ("
                 << example::Person::PhoneType_Name(phone.type()) << ")" << endl;
        }
    }
    cout << endl;
}

// Demonstrates advanced protobuf features with well-known types
void demonstrate_advanced_usage() {
    cout << "=== Advanced Protobuf Example ===" << endl;

    // Create an event with timestamps and duration
    advanced_example::Event event;
    event.set_name("Conference Talk");

    // Set creation timestamp to now
    *event.mutable_created_at() = TimeUtil::GetCurrentTime();

    // Set duration to 1 hour
    *event.mutable_duration() = TimeUtil::HoursToDuration(1.5);

    // Set location
    advanced_example::Event::Location* location = event.mutable_location();
    location->set_latitude(37.7749);
    location->set_longitude(-122.4194);
    location->set_address("San Francisco, CA");

    // Add metadata using Any
    google::protobuf::Any* metadata = event.add_metadata();
    example::Person speaker;
    speaker.set_name("Jane Smith");
    speaker.set_email("jane@example.com");
    metadata->PackFrom(speaker);

    // Display the event
    cout << "Event: " << event.name() << endl;
    cout << "Created: " << TimeUtil::ToString(event.created_at()) << endl;
    cout << "Duration: " << TimeUtil::ToString(event.duration()) << endl;
    cout << "Location: " << event.location().address()
         << " (" << event.location().latitude() << ", "
         << event.location().longitude() << ")" << endl;

    // Unpack metadata
    if (event.metadata_size() > 0) {
        const auto& any_metadata = event.metadata(0);
        if (any_metadata.Is<example::Person>()) {
            example::Person unpacked_speaker;
            any_metadata.UnpackTo(&unpacked_speaker);
            cout << "Speaker: " << unpacked_speaker.name()
                 << " (" << unpacked_speaker.email() << ")" << endl;
        }
    }
    cout << endl;
}

// Demonstrates serialization and deserialization
void demonstrate_serialization() {
    cout << "=== Serialization Example ===" << endl;

    // Create and populate a person
    example::Person original_person;
    original_person.set_name("Alice Johnson");
    original_person.set_id(5678);
    original_person.set_email("alice@example.com");

    // Serialize to string
    string serialized_data;
    original_person.SerializeToString(&serialized_data);
    cout << "Serialized data size: " << serialized_data.size() << " bytes" << endl;

    // Deserialize from string
    example::Person deserialized_person;
    deserialized_person.ParseFromString(serialized_data);

    cout << "Deserialized person:" << endl;
    cout << "  Name: " << deserialized_person.name() << endl;
    cout << "  ID: " << deserialized_person.id() << endl;
    cout << "  Email: " << deserialized_person.email() << endl;
    cout << endl;
}

int main() {
    // Verify that the version of the library that we linked against is
    // compatible with the version of the headers we compiled against.
    GOOGLE_PROTOBUF_VERIFY_VERSION;

    cout << "Protobuf Example Client" << endl;
    cout << "Using protobuf version: " << GOOGLE_PROTOBUF_VERSION << endl << endl;

    demonstrate_basic_usage();
    demonstrate_advanced_usage();
    demonstrate_serialization();

    // Optional: Delete all global objects allocated by libprotobuf.
    google::protobuf::ShutdownProtobufLibrary();

    return 0;
}