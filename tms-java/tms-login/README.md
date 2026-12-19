# 工程简介

管理端登录模块，用于处理登录认证以及用户登录信息获取

# 延伸阅读

## `sentinel`配置参考

https://sentinelguard.io/zh-cn/docs/basic-api-resource-rule.html

## 本地联调：验证码启动配置

验证码开关在服务启动时确定，不提供网络接口动态修改。生产环境默认开启。

同时关闭管理端图形验证码和司机端短信验证码：

```bash
LOGIN_CAPTCHA_VERIFY_ENABLED=false \
LOGIN_SMS_CAPTCHA_VERIFY_ENABLED=false \
java -jar tms-login/target/tms-login-1.0.0-SNAPSHOT.jar
```

`tms-oauth2` 也需要使用相同的短信验证码配置：

```bash
LOGIN_SMS_CAPTCHA_VERIFY_ENABLED=false \
java -jar tms-oauth2/target/tms-oauth2-1.0.0-SNAPSHOT.jar
```

短信验证关闭后不会调用短信服务，司机登录固定使用测试码 `123456`。测试码可通过
`LOGIN_CAPTCHA_TEST_CODE` 修改。

也可以使用 Spring Boot 启动参数，效果相同：

```bash
java -jar app.jar \
  --login.captcha.verify-enabled=false \
  --login.captcha.sms-verify-enabled=false
```
