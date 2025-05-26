#pragma once

#include <QJsonObject>
#include <QJsonArray>
#include <QRegularExpression>
#include <QSet>

class JsonComparator {
public:
    struct CompareOptions {
        CompareOptions() 
            : maxArraySizeDifference(1)
            , compareValues(false)
            , maxRecursionDepth(50)
        {}
        
        // Validates and sets the maximum array size difference
        void setMaxArraySizeDifference(int value) {
            maxArraySizeDifference = value < 0 ? 0 : value;
        }
        
        // Validates and sets the maximum recursion depth
        void setMaxRecursionDepth(int value) {
            maxRecursionDepth = value < 1 ? 1 : value;
        }
        
        int maxArraySizeDifference;     // Maximum allowed difference in array sizes
        bool compareValues;             // If true, compares values, if false - only structure
        int maxRecursionDepth;          // Maximum depth for recursive comparison
        QSet<QString> excludeFromComparison; // Keys to exclude from comparison
        QSet<QString> valueCompareKeys;      // Keys that should compare values even if compareValues is false
    };

    // Returns false if either json is invalid or comparison fails
    static bool compareJson(const QJsonObject& json1, 
                          const QJsonObject& json2, 
                          const CompareOptions& options = CompareOptions());

private:
    static bool compareValues(const QJsonValue& val1, 
                            const QJsonValue& val2, 
                            const CompareOptions& options,
                            int currentDepth = 0);
                            
    static bool compareArrays(const QJsonArray& arr1, 
                            const QJsonArray& arr2, 
                            const CompareOptions& options,
                            int currentDepth = 0);
                            
    static bool compareObjects(const QJsonObject& obj1, 
                             const QJsonObject& obj2, 
                             const CompareOptions& options,
                             int currentDepth = 0);
                             
    static bool isHashString(const QString& str) noexcept;
    static bool compareHashes(const QString& hash1, const QString& hash2) noexcept;
    
    // Validates JSON value
    static bool isValidValue(const QJsonValue& value) noexcept;
};
