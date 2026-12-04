
#include <iostream>
#include <vector>
#include <cassert>
#include "../src/repositories/CallRepository.h"


void testGetNonExistentCall()
{
    CallRepository repository;

    auto missingCall = repository.getCallById(999);

    assert(!missingCall.has_value());
}


void testGetCallWithoutNotes()
{
    CallRepository repository;

    auto call = repository.getCallById(11);

    assert(call.has_value());
    assert(call->notes.empty());
}


void testGetCallWithNotes()
{
    CallRepository repository;

    auto call = repository.getCallById(1);

    assert(call.has_value());
    assert(call->id == 1);
    assert(!call->notes.empty());

    //Ensures that certain notes belong to same call
    for (const auto& note : call->notes)
    {
        assert(note.call_id == call->id);
    }

}


void testArchiveExistingCall()
{
    CallRepository repository;

    auto archived = repository.archiveCall(1);

    assert(archived.has_value());
    assert(archived->is_archived);

    auto updatedCall = repository.getCallById(1);

    assert(updatedCall.has_value());
    assert(updatedCall->is_archived);
}


void testArchiveNonExistentCall()
{
    CallRepository repository;

    auto missingArchive = repository.archiveCall(999);

    assert(!missingArchive.has_value());
}


void testGetAllActiveCalls()
{
    CallRepository repository;

    auto initialCalls = repository.getAllCalls();

    assert(!initialCalls.empty());

    auto archived = repository.archiveCall(1);

    assert(archived.has_value());

    std::vector<Call> activeCalls = repository.getAllCalls();

    assert(!activeCalls.empty());

    //After archiving a call, the number of active calls should decrease by one
    assert(activeCalls.size() == initialCalls.size() - 1);

    for (const auto& activeCall : activeCalls)
    {
        assert(!activeCall.is_archived);
        assert(activeCall.id != 1);
    }
}

int main()
{

    // Create repository and load calls and notes from JSON files
    CallRepository repository;

    // Search for a call that does not exist
    testGetNonExistentCall();

    // Get a call that exists but has no notes
    testGetCallWithoutNotes();

    // Get an existing call and check its notes
    testGetCallWithNotes();

    // Archive an existing call
    testArchiveExistingCall();

    // Try to archive a call that does not exist
    testArchiveNonExistentCall();

    // Get all non-archived calls
    testGetAllActiveCalls();

    std::cout << "All repository tests passed!" << std::endl;

    return 0;
}
