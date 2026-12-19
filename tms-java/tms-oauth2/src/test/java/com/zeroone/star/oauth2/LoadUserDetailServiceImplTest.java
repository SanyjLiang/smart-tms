package com.zeroone.star.oauth2;

import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.metadata.TableInfoHelper;
import com.zeroone.cloud.oauth2.entity.SecurityUser;
import com.zeroone.star.oauth2.config.Oauth2Properties;
import com.zeroone.star.oauth2.entity.User;
import com.zeroone.star.oauth2.service.IRoleService;
import com.zeroone.star.oauth2.service.IUserService;
import com.zeroone.star.oauth2.service.impl.oauth2.LoadUserDetailServiceImpl;
import org.apache.ibatis.builder.MapperBuilderAssistant;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.InjectMocks;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.test.util.ReflectionTestUtils;

import java.util.List;

import static org.junit.jupiter.api.Assertions.assertSame;
import static org.junit.jupiter.api.Assertions.assertTrue;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

@ExtendWith(MockitoExtension.class)
class LoadUserDetailServiceImplTest {

    @Mock
    private IUserService userService;
    @Mock
    private IRoleService roleService;

    @InjectMocks
    private LoadUserDetailServiceImpl loadUserDetailService;

    @BeforeEach
    void setUp() {
        TableInfoHelper.initTableInfo(new MapperBuilderAssistant(new MybatisConfiguration(), ""), User.class);
        Oauth2Properties properties = new Oauth2Properties();
        properties.setMgrId("tms-manager");
        properties.setUserId("tms-app");
        ReflectionTestUtils.setField(loadUserDetailService, "properties", properties);
    }

    @Test
    void shouldLoadEmployeeWithinSpecifiedEnterprise() {
        User user = new User();
        user.setId(10L);
        user.setUsername("admin");
        user.setPassword("encoded-password");
        user.setEnterpriseId(2L);
        user.setAdministratorFlag(0);
        when(userService.getOne(any())).thenReturn(user);
        when(roleService.listRoleByUserId(10L)).thenReturn(List.of());

        SecurityUser result = loadUserDetailService.loadUserDetail("admin", "tms-manager", 2L);

        assertSame(user, result.getExtendsObject());
        @SuppressWarnings({"rawtypes", "unchecked"})
        ArgumentCaptor<LambdaQueryWrapper<User>> captor =
                (ArgumentCaptor) ArgumentCaptor.forClass(LambdaQueryWrapper.class);
        verify(userService).getOne(captor.capture());
        assertTrue(captor.getValue().getSqlSegment().contains("login_name"));
        assertTrue(captor.getValue().getSqlSegment().contains("enterprise_id"));
    }
}
