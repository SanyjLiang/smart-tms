package com.zeroone.star.project.config;

import com.baomidou.mybatisplus.core.handlers.MetaObjectHandler;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.util.BusinessMaterialHelper;
import org.apache.ibatis.reflection.MetaObject;
import org.mybatis.spring.annotation.MapperScan;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.ComponentScan;
import org.springframework.context.annotation.Configuration;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：初始化mybatis及审计字段自动填充
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @version 1.0.0
 */
@Configuration
@ComponentScan("com.zeroone.star.project.config.mybatis")
@MapperScan("com.zeroone.star.project.mapper")
public class MyBatisInit {
    @Autowired(required = false)
    UserHolder userHolder;

    @Bean
    public MetaObjectHandler metaObjectHandler() {
        return new MetaObjectHandler() {
            @Override
            public void insertFill(MetaObject metaObject) {
                LocalDateTime now = LocalDateTime.now();
                this.strictInsertFill(metaObject, "createTime", LocalDateTime.class, now);
                this.strictInsertFill(metaObject, "updateTime", LocalDateTime.class, now);

                UserDTO user = BusinessMaterialHelper.getCurrentUserSafely(userHolder);
                this.strictInsertFill(metaObject, "createUserId", Long.class,
                        BusinessMaterialHelper.resolveUserId(user));
                this.strictInsertFill(metaObject, "createUserName", String.class,
                        BusinessMaterialHelper.resolveUserName(user));
                Long enterpriseId = BusinessMaterialHelper.resolveEnterpriseId(user);
                if (enterpriseId != null) {
                    this.strictInsertFill(metaObject, "enterpriseId", Long.class, enterpriseId);
                }
            }

            @Override
            public void updateFill(MetaObject metaObject) {
                this.strictUpdateFill(metaObject, "updateTime", LocalDateTime.class, LocalDateTime.now());
            }
        };
    }
}
