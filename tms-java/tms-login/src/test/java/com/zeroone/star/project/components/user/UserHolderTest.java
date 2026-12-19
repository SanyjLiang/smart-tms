package com.zeroone.star.project.components.user;

import com.zeroone.star.project.components.jwt.JwtComponent;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.Test;
import org.springframework.mock.web.MockHttpServletRequest;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.mockito.Mockito.mock;
import static org.mockito.Mockito.verifyNoInteractions;
import static org.mockito.Mockito.when;

class UserHolderTest {

    private final JwtComponent jwtComponent = mock(JwtComponent.class);
    private final UserHolder userHolder = new UserHolder();

    @AfterEach
    void tearDown() {
        RequestContextHolder.resetRequestAttributes();
    }

    @Test
    void shouldIgnoreForgedUserHeaderWithoutAuthorization() {
        ReflectionTestUtils.setField(userHolder, "jwtComponent", jwtComponent);
        MockHttpServletRequest request = new MockHttpServletRequest();
        request.addHeader("user", "{\"id\":\"999\",\"enterpriseId\":999,\"roles\":[\"admin\"]}");
        RequestContextHolder.setRequestAttributes(new ServletRequestAttributes(request));

        assertNull(userHolder.getCurrentUser());
        verifyNoInteractions(jwtComponent);
    }

    @Test
    void shouldBuildUserFromVerifiedAuthorizationToken() throws Exception {
        ReflectionTestUtils.setField(userHolder, "jwtComponent", jwtComponent);
        MockHttpServletRequest request = new MockHttpServletRequest();
        request.addHeader("Authorization", "Bearer signed-token");
        request.addHeader("user", "{\"id\":\"999\",\"enterpriseId\":999,\"roles\":[\"admin\"]}");
        RequestContextHolder.setRequestAttributes(new ServletRequestAttributes(request));
        when(jwtComponent.defaultRsaVerify("signed-token")).thenReturn(
                "{\"id\":\"10\",\"sub\":\"tester\",\"enterpriseId\":1,\"roles\":[\"employee\"]}");

        UserDTO user = userHolder.getCurrentUser();

        assertEquals("10", user.getId());
        assertEquals("tester", user.getUsername());
        assertEquals(1L, user.getEnterpriseId());
        assertEquals("employee", user.getRoles().get(0));
    }
}
