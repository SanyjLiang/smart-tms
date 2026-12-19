package com.zeroone.star.project.j7.maintain;

import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import org.junit.jupiter.api.Test;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;

import java.lang.reflect.Method;
import java.util.Arrays;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;

class InsuranceApisContractTest {

    @Test
    void exposesTagAndFiveEndpointContracts() throws NoSuchMethodException {
        Tag tag = InsuranceApis.class.getAnnotation(Tag.class);
        assertNotNull(tag);
        assertEquals("保险管理", tag.name());

        assertGetMapping("queryInsurancePage", "/page/query");
        assertPostMapping("addInsurance", "/add");
        assertPutMapping("modifyInsurance", "/modify");
        assertDeleteMapping("removeInsurance", "/delete");
        assertGetMapping("exportInsurance", "/export");
    }

    private static void assertGetMapping(String name, String path) throws NoSuchMethodException {
        Method method = findMethod(name);
        Operation operation = method.getAnnotation(Operation.class);
        GetMapping mapping = method.getAnnotation(GetMapping.class);
        assertNotNull(operation);
        assertNotNull(mapping);
        assertEquals(path, mapping.value()[0]);
    }

    private static void assertPostMapping(String name, String path) throws NoSuchMethodException {
        Method method = findMethod(name);
        assertNotNull(method.getAnnotation(Operation.class));
        PostMapping mapping = method.getAnnotation(PostMapping.class);
        assertNotNull(mapping);
        assertEquals(path, mapping.value()[0]);
    }

    private static void assertPutMapping(String name, String path) throws NoSuchMethodException {
        Method method = findMethod(name);
        assertNotNull(method.getAnnotation(Operation.class));
        PutMapping mapping = method.getAnnotation(PutMapping.class);
        assertNotNull(mapping);
        assertEquals(path, mapping.value()[0]);
    }

    private static void assertDeleteMapping(String name, String path) throws NoSuchMethodException {
        Method method = findMethod(name);
        assertNotNull(method.getAnnotation(Operation.class));
        DeleteMapping mapping = method.getAnnotation(DeleteMapping.class);
        assertNotNull(mapping);
        assertEquals(path, mapping.value()[0]);
    }

    private static Method findMethod(String name) throws NoSuchMethodException {
        return Arrays.stream(InsuranceApis.class.getDeclaredMethods())
                .filter(method -> name.equals(method.getName()))
                .findFirst()
                .orElseThrow(() -> new NoSuchMethodException(name));
    }
}
