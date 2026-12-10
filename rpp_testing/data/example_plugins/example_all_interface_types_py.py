from rpp_plugin_types.rpp_testing.TestInterfaceAll import TestInterfaceAll


class AllInterfaceTypesPy(TestInterfaceAll):
    def __init__(self, *, returned=False):
        self._returned = returned

    def funcEmpty(self):
        pass

    def funcWithSimpleParams(self, paramFloat, paramBool):
        return paramFloat * (2 if paramBool else 1)

    def funcWithStructParam(self, paramStruct1, paramStruct2):
        return {
            "x": paramStruct1.x + paramStruct2.linear,
            "y": paramStruct1.y + paramStruct2.angular,
            "theta": paramStruct1.theta + (paramStruct2.linear + paramStruct2.angular) / 2,
        }

    def funcWithListParam(self, paramListFloat, paramListStruct):
        return list(paramListFloat) + [point.x + point.y for point in paramListStruct]

    def funcWithListOfStructParam(self, paramListStruct):
        return [
            {"linear": point.x + point.y, "angular": point.theta,
             "struct1": {"x": 2 * point.x, "y": 2 * point.y, "theta": 2 * point.theta}}
            for point in paramListStruct
        ]

    def funcWithMultipleSimpleReturns(self):
        return 3.14, True

    def funcWithMultipleStructReturns(self):
        return (
            {"x": 1.0, "y": 2.0, "theta": 3.0},
            {"linear": 4.0, "angular": 5.0, "struct1": {"x": 2.0, "y": 3.0, "theta": 4.0}},
        )

    def funcWithMultipleListReturns(self):
        return [1.0, 2.0, 3.0], [
            {"x": 4.0, "y": 5.0, "theta": 6.0},
            {"x": 7.0, "y": 8.0, "theta": 9.0},
        ]

    def funcWithInterfaceReturn(self):
        return AllInterfaceTypesPy(returned=True)

    def funcWithTextReturn(self):
        return "returned Python fixture" if self._returned else "Python fixture"

    def funcWithDataReturn(self):
        return bytes((17, 81))
