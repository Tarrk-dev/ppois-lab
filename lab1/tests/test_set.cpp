#include "Set.h"

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <variant>

namespace {
Set setOf(const std::string& text) {
    return Set::fromString(text);
}

SetElement elementOf(const std::string& text) {
    return SetElement::fromString(text);
}
}

TEST(SetTest, EmptyAndCardinality) {
    const Set empty;
    EXPECT_TRUE(empty.isEmpty());
    EXPECT_EQ(empty.cardinality(), 0U);
    EXPECT_EQ(empty, setOf("{}"));
    EXPECT_FALSE(setOf("{{}}").isEmpty());
    EXPECT_EQ(setOf("{{}}").cardinality(), 1U);
}

TEST(SetTest, ParsesNestedSetsIncludingEmptyAndDuplicates) {
    const Set set = setOf("{a, b, c, {a, b}, {}, {a, {c}}, a, {b, a}}");
    EXPECT_EQ(set.cardinality(), 6U);
    EXPECT_TRUE(set[elementOf("{b,a}")]);
    EXPECT_TRUE(set[elementOf("{}")]);
    EXPECT_TRUE(set[elementOf("{a,{c}}")]);
    EXPECT_FALSE(set[elementOf("{c,a}")]);
}

TEST(SetTest, WhitespaceAndMultiCharacterAtomsAreSupported) {
    EXPECT_EQ(setOf(" { alpha,\n beta, { 123,  alpha } } \t"),
              setOf("{{alpha,123},beta,alpha}"));
}

TEST(SetTest, EqualityIgnoresOrderAtEveryDepth) {
    EXPECT_EQ(setOf("{a, {b, {c,d}}, e}"), setOf("{e, {{d,c}, b}, a}"));
    EXPECT_NE(setOf("{a,b}"), setOf("{a,c}"));
    EXPECT_NE(setOf("{a}"), setOf("{a,b}"));
    EXPECT_NE(setOf("{a}"), setOf("{{a}}"));
}

TEST(SetTest, AddsAtomsAndRejectsDuplicates) {
    Set set;
    EXPECT_TRUE(set.add(SetElement("a")));
    EXPECT_FALSE(set.add(SetElement("a")));
    EXPECT_TRUE(set.add(SetElement("b")));
    EXPECT_EQ(set.cardinality(), 2U);
}

TEST(SetTest, AddsNestedSetsAndRejectsStructuralDuplicates) {
    Set set;
    EXPECT_TRUE(set.add(SetElement(setOf("{a,b}"))));
    EXPECT_FALSE(set.add(SetElement(setOf("{b,a}"))));
    EXPECT_TRUE(set.add(SetElement(Set())));
    EXPECT_EQ(set.cardinality(), 2U);
}

TEST(SetTest, RemovesAtomsAndNestedElements) {
    Set set = setOf("{a,b,{c,d}}");
    EXPECT_TRUE(set.remove(elementOf("b")));
    EXPECT_TRUE(set.remove(elementOf("{d,c}")));
    EXPECT_FALSE(set.remove(elementOf("missing")));
    EXPECT_EQ(set, setOf("{a}"));
}

TEST(SetTest, MembershipDoesNotSearchInsideNestedSets) {
    const Set set = setOf("{{a},b}");
    EXPECT_FALSE(set[SetElement("a")]);
    EXPECT_TRUE(set[elementOf("{a}")]);
    EXPECT_TRUE(set[elementOf("b")]);
}

TEST(SetTest, CopiesAreIndependentAndNestedValuesAreSnapshots) {
    Set nested = setOf("{a}");
    Set outer;
    outer.add(SetElement(nested));
    Set copied(outer);
    Set assigned;
    assigned = outer;
    nested.add(SetElement("b"));
    outer.remove(elementOf("{a}"));
    EXPECT_EQ(copied, setOf("{{a}}"));
    EXPECT_EQ(assigned, copied);
    EXPECT_TRUE(outer.isEmpty());
    EXPECT_EQ(nested, setOf("{a,b}"));
}

TEST(SetTest, SelfNestingStoresValueWithoutCycle) {
    Set set = setOf("{a}");
    EXPECT_TRUE(set.add(SetElement(set)));
    EXPECT_EQ(set, setOf("{a,{a}}"));
    EXPECT_FALSE(set[elementOf("{a,{a}}")]);
}

TEST(SetTest, UnionPreservesOperands) {
    const Set first = setOf("{a,{b,c}}");
    const Set second = setOf("{{c,b},d}");
    EXPECT_EQ(first + second, setOf("{a,{b,c},d}"));
    EXPECT_EQ(first + second, second + first);
    EXPECT_EQ(first, setOf("{a,{b,c}}"));
    EXPECT_EQ(second, setOf("{{c,b},d}"));
    EXPECT_EQ(first + Set(), first);
}

TEST(SetTest, UnionAssignmentAndSelfUnion) {
    Set set = setOf("{a,b}");
    EXPECT_EQ(&(set += setOf("{b,c}")), &set);
    EXPECT_EQ(set, setOf("{a,b,c}"));
    set += set;
    EXPECT_EQ(set, setOf("{a,b,c}"));
}

TEST(SetTest, IntersectionAndAssignment) {
    Set first = setOf("{a,{b,c},d}");
    const Set second = setOf("{{c,b},e}");
    EXPECT_EQ(first * second, setOf("{{b,c}}"));
    EXPECT_EQ(first * second, second * first);
    EXPECT_TRUE((first * Set()).isEmpty());
    EXPECT_EQ(&(first *= second), &first);
    EXPECT_EQ(first, setOf("{{b,c}}"));
    first *= first;
    EXPECT_EQ(first, setOf("{{b,c}}"));
}

TEST(SetTest, DifferenceAndAssignment) {
    Set first = setOf("{a,b,{c,d}}");
    const Set second = setOf("{b,{d,c},z}");
    EXPECT_EQ(first - second, setOf("{a}"));
    EXPECT_EQ(second - first, setOf("{z}"));
    EXPECT_EQ(first - Set(), first);
    EXPECT_EQ(&(first -= second), &first);
    EXPECT_EQ(first, setOf("{a}"));
    first -= first;
    EXPECT_TRUE(first.isEmpty());
}

TEST(SetTest, PowerSetOfEmptySet) {
    EXPECT_EQ(Set().powerSet(), setOf("{{}}"));
}

TEST(SetTest, PowerSetOfTwoElements) {
    const Set original = setOf("{a,b}");
    const Set expected = setOf("{{},{a},{b},{a,b}}");
    EXPECT_EQ(original.powerSet(), expected);
    EXPECT_EQ(original, setOf("{a,b}"));
}

TEST(SetTest, PowerSetTreatsNestedSetsAsSingleElements) {
    const Set original = setOf("{a,{b}}");
    EXPECT_EQ(original.powerSet(), setOf("{{},{a},{{b}},{a,{b}}}"));
    const auto result = setOf("{a,b,c,{a,b},{},{a,{c}}}").powerSet();
    EXPECT_EQ(result.cardinality(), 64U);
    EXPECT_TRUE(result[elementOf("{}")]);
    EXPECT_TRUE(result[elementOf("{a,b,c,{a,b},{},{a,{c}}}")]);
}

TEST(SetTest, RejectsMalformedSetStrings) {
    for (const auto* text : {"", "a", "{", "{a", "{a,}", "{,a}", "{a,,b}", "{a b}",
                             "{{a}", "{a}}", "{a} extra", "{a}{b}", "{a,{b,}}"}) {
        EXPECT_THROW(Set::fromString(text), std::invalid_argument) << text;
    }
}

TEST(SetElementTest, AtomValidation) {
    EXPECT_NO_THROW(SetElement("alpha"));
    for (const auto* atom : {"", "a b", "a,b", "a{b", "a}b", "a\t"}) {
        EXPECT_THROW(SetElement{atom}, std::invalid_argument) << atom;
    }
}

TEST(SetElementTest, NestedValueAndEquality) {
    const SetElement atom("a");
    const SetElement nested(setOf("{a,b}"));
    EXPECT_FALSE(atom.isSet());
    EXPECT_TRUE(nested.isSet());
    EXPECT_EQ(nested.asSet(), setOf("{b,a}"));
    EXPECT_THROW(atom.asSet(), std::bad_variant_access);
    EXPECT_NE(atom, nested);
    EXPECT_NE(atom, SetElement("b"));
    EXPECT_EQ(atom, elementOf("a"));
    EXPECT_EQ(nested, elementOf("{b,a}"));
}

TEST(SetElementTest, ParseOneValueOnly) {
    EXPECT_EQ(elementOf("  atom  "), SetElement("atom"));
    EXPECT_EQ(elementOf(" { {a}, b } "), SetElement(setOf("{{a},b}")));
    for (const auto* text : {"", "a b", "a,b", "}", "{a}x", "{a,"}) {
        EXPECT_THROW(SetElement::fromString(text), std::invalid_argument) << text;
    }
}

TEST(SetElementTest, StreamReadingAndWriting) {
    std::stringstream stream("atom {a,b} }");
    SetElement element("initial");
    ASSERT_TRUE(stream >> element);
    EXPECT_EQ(element, SetElement("atom"));
    ASSERT_TRUE(stream >> element);
    EXPECT_EQ(element, elementOf("{b,a}"));
    EXPECT_FALSE(stream >> element);
    EXPECT_EQ(element, elementOf("{a,b}"));
    std::ostringstream output;
    output << SetElement("atom") << ' ' << element;
    EXPECT_EQ(output.str(), "atom {a, b}");
}

TEST(SetTest, StreamRoundTripAndMultipleObjects) {
    const Set initial = setOf("{a,{b}, {}}");
    std::stringstream stream;
    stream << initial << ' ' << Set();
    EXPECT_EQ(stream.str(), "{a, {b}, {}} {}");
    Set first, second = initial;
    ASSERT_TRUE(stream >> first);
    ASSERT_TRUE(stream >> second);
    EXPECT_EQ(first, initial);
    EXPECT_TRUE(second.isEmpty());
}

TEST(SetTest, StreamFailureDoesNotModifyPreviousValue) {
    const Set original = setOf("{a}");
    for (const auto* text : {"{b,", "abc", "", "{b,,c}"}) {
        Set set(original);
        std::istringstream input(text);
        EXPECT_FALSE(input >> set);
        EXPECT_EQ(set, original);
    }
}
