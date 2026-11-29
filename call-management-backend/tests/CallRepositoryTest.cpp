
#include <iostream>
#include <vector>
#include <cassert>
#include "../src/repositories/CallRepository.h"

int main()
{

    // Create repository and load calls and notes from JSON files
    CallRepository repository;

    // Search for a call that does not exist
    auto missingCall = repository.getCallById(999);

    assert(!missingCall.has_value());

    // Get a call that exists but has no notes
    auto call11 = repository.getCallById(11);

    assert(call11.has_value());
    assert(call11->notes.empty());

    // Get an existing call and check its notes
    auto call = repository.getCallById(1);

    assert(call.has_value());
    assert(call->id == 1);
    assert(!call->notes.empty());

    // Archive an existing call
    auto archived = repository.archiveCall(1);

    assert(archived.has_value());
    assert(archived->is_archived);

    // Try to archive a call that does not exist
    auto missingArchive = repository.archiveCall(999);

    assert(!missingArchive.has_value());

    
    // Get all non-archived calls
    std::vector<Call> activeCalls = repository.getAllCalls();

    for (const auto& activeCall : activeCalls)
    {
        assert(!activeCall.is_archived);
        assert(activeCall.id != 1);
    }

    std::cout << "All repository tests passed!" << std::endl;

    return 0;
}
