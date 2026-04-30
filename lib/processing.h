#pragma once

#include <vector>
#include <optional>
#include <string>
#include <filesystem>
#include <functional>
#include <memory>
#include <fstream>
#include <sstream>
#include <iostream>
#include <expected>

template <typename Key, typename Value>
struct KV {
    using key_type = Key;
    using value_type = Value;

	Key key;
	Value value;

    bool operator==(const KV& other) const = default;
};

template <typename Base, typename Joined>
struct JoinResult {
	Base base;
	std::optional<Joined> joined;

    bool operator==(const JoinResult& other) const = default;
};


#include "Filter.h"
#include "AsVector.h"
#include "AsDataFlow.h"
#include "OpenFiles.h"
#include "Dir.h"
#include "Split.h"
#include "Out.h"
#include "Transform.h"
#include "Write.h"
#include "Join.h"
#include "DropNullopt.h"
#include "SplitExpected.h"
#include "AggregateByKey.h"

