package com.zeroone.star.j1.menu.config;

import com.zeroone.star.project.exception.EhResultWrapper;
import com.zeroone.star.project.vo.JsonVO;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.ComponentScan;
import org.springframework.context.annotation.Configuration;

/**
 * 菜单服务公共组件初始化。
 */
@Configuration
@ComponentScan({
        "com.zeroone.star.project.config.swagger",
        "com.zeroone.star.project.exception",
        "com.zeroone.star.project.components.jwt",
        "com.zeroone.star.project.components.user",
        "com.zeroone.star.project.components.cache"
})
public class ComponentInit {

    @Bean
    public EhResultWrapper ehResultWrapper() {
        return (message, status) -> JsonVO.create(null, status.getCode(), message);
    }
}
