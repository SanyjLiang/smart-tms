package com.zeroone.star.j9.transport.config;

import com.zeroone.star.project.exception.EhResultWrapper;
import com.zeroone.star.project.vo.JsonVO;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.ComponentScan;
import org.springframework.context.annotation.Configuration;

@Configuration
@ComponentScan({
        "com.zeroone.star.project.config.swagger",
        "com.zeroone.star.project.config.mybatis",
        "com.zeroone.star.project.exception",
        "com.zeroone.star.project.components.jwt",
        "com.zeroone.star.project.components.user",
        "com.zeroone.star.project.components.excel",
        "com.zeroone.star.project.components.fastdfs"
})
public class ComponentInit {

    @Bean
    public EhResultWrapper ehResultWrapper() {
        return JsonVO::create;
    }
}