#include "JsonComparator.h"

bool JsonComparator::isValidValue(const QJsonValue& value) noexcept {
    if (value.isNull() || value.isUndefined())
        return false;
        
    if (value.isObject() && value.toObject().isEmpty())
        return false;
        
    if (value.isArray() && value.toArray().isEmpty())
        return false;
        
    return true;
}

bool JsonComparator::compareJson(const QJsonObject& json1, 
                               const QJsonObject& json2, 
                               const CompareOptions& options) {
    // Validate input objects
    if (json1.isEmpty() || json2.isEmpty())
        return false;
        
    return compareObjects(json1, json2, options, 0);
}

bool JsonComparator::compareValues(const QJsonValue& val1, 
                                 const QJsonValue& val2,
                                 const CompareOptions& options,
                                 int currentDepth) {
    // Check recursion depth
    if (currentDepth >= options.maxRecursionDepth)
        return false;
        
    // Validate input values
    if (!isValidValue(val1) || !isValidValue(val2))
        return false;
        
    // If types don't match, structures are different
    if (val1.type() != val2.type())
        return false;

    switch (val1.type()) {
        case QJsonValue::Object:
            return compareObjects(val1.toObject(), val2.toObject(), options, currentDepth + 1);
        
        case QJsonValue::Array:
            return compareArrays(val1.toArray(), val2.toArray(), options, currentDepth + 1);
        
        case QJsonValue::String: {
            if (!options.compareValues) {
                // If it looks like a hash, compare hash structure
                if (isHashString(val1.toString()) && isHashString(val2.toString())) {
                    return compareHashes(val1.toString(), val2.toString());
                }
                return true; // Don't compare values, only structure
            }
            return val1 == val2;
        }
        
        default:
            return options.compareValues ? val1 == val2 : true;
    }
}

bool JsonComparator::compareArrays(const QJsonArray& arr1, 
                                 const QJsonArray& arr2,
                                 const CompareOptions& options,
                                 int currentDepth) {
    // Check recursion depth
    if (currentDepth >= options.maxRecursionDepth)
        return false;
        
    // Check size difference
    if (abs(arr1.size() - arr2.size()) > options.maxArraySizeDifference)
        return false;

    // Create copies for modification during comparison
    QJsonArray remaining1 = arr1;
    QJsonArray remaining2 = arr2;

    // Try to match elements
    for (int i = remaining1.size() - 1; i >= 0; --i) {
        bool found = false;
        
        for (int j = remaining2.size() - 1; j >= 0; --j) {
            if (compareValues(remaining1[i], remaining2[j], options, currentDepth + 1)) {
                remaining1.removeAt(i);
                remaining2.removeAt(j);
                found = true;
                break;
            }
        }

        // If no match found and we're not within allowed size difference
        if (!found && remaining2.size() > options.maxArraySizeDifference) {
            return false;
        }
    }

    // Check if remaining unmatched elements are within allowed difference
    return remaining1.size() <= options.maxArraySizeDifference && 
           remaining2.size() <= options.maxArraySizeDifference;
}

bool JsonComparator::compareObjects(const QJsonObject& obj1, 
                                  const QJsonObject& obj2,
                                  const CompareOptions& options,
                                  int currentDepth) {
    // Check recursion depth
    if (currentDepth >= options.maxRecursionDepth)
        return false;
        
    // Get all keys from both objects
    QSet<QString> keys;
    for (const QString& key : obj1.keys()) {
        if (!options.excludeFromComparison.contains(key)) {
            keys.insert(key);
        }
    }
    for (const QString& key : obj2.keys()) {
        if (!options.excludeFromComparison.contains(key)) {
            keys.insert(key);
        }
    }

    // Compare each key
    for (const QString& key : keys) {
        // If key doesn't exist in one of objects, structures don't match
        if (!obj1.contains(key) || !obj2.contains(key)) {
            return false;
        }

        // Determine if we should compare values for this key
        CompareOptions keyOptions = options;
        if (options.valueCompareKeys.contains(key)) {
            keyOptions.compareValues = true;
        }

        if (!compareValues(obj1[key], obj2[key], keyOptions, currentDepth + 1)) {
            return false;
        }
    }

    return true;
}

bool JsonComparator::isHashString(const QString& str) noexcept {
    if (str.isEmpty())
        return false;
        
    static QRegularExpression hashPattern("^0x[0-9A-Fa-f]+$");
    return hashPattern.match(str).hasMatch();
}

bool JsonComparator::compareHashes(const QString& hash1, const QString& hash2) noexcept {
    // Compare only hash structure (length and format)
    return !hash1.isEmpty() && !hash2.isEmpty() &&
           hash1.length() == hash2.length() && 
           isHashString(hash1) && 
           isHashString(hash2);
} 