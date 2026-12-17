create_executable_project(AllTests)
target_link_libraries(AllTests Set SinglyLinkedList StackOnList StackOnMass QueueOnList QueueOnMass gtest gtest_main)
add_test(NAME AllTests COMMAND AllTests)
