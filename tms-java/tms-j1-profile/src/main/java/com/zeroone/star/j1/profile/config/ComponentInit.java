package com.zeroone.star.j1.profile.config;

import com.zeroone.star.project.exception.EhResultWrapper;
import com.zeroone.star.project.vo.JsonVO;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.ComponentScan;
import org.springframework.context.annotation.Configuration;

/**
 * <p>
 * 描述：初始化自定义组件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Configuration
@ComponentScan({
        "com.zeroone.star.project.config.swagger",
        "com.zeroone.star.project.exception",
        "com.zeroone.star.project.components.excel",
        "com.zeroone.star.project.components.jwt",
        "com.zeroone.star.project.components.user",
        // 短信组件（SmsComponent / KeyConfig）在公共模块里没有默认被扫描，
        // 个人中心换绑手机号要用，必须显式加进来，否则启动时报“找不到 SmsComponent”
        "com.zeroone.star.project.components.sms.aliyun",
        // 注意：这里刻意不扫描 components.fastdfs —— FastDfsClientComponent 带 @EnableFastdfsClient，
        // 引入后会强制初始化 FastDFS 连接池（连不上 tracker 直接启动失败），而个人中心不涉及文件上传
})
public class ComponentInit {
    @Bean
    public EhResultWrapper ehResultWrapper() {
        return (message, status) -> JsonVO.create(null, status.getCode(), message);
    }
}
