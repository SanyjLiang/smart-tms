package com.zeroone.star.oauth2.config;

import com.zeroone.star.project.components.sms.aliyun.KeyConfig;
import com.zeroone.star.project.components.sms.aliyun.PnsComponent;
import org.springframework.context.annotation.Configuration;
import org.springframework.context.annotation.Import;

/**
 * 初始化自定义组件。
 */
@Configuration
@Import({PnsComponent.class, KeyConfig.class})
public class ComponentInit {
}
