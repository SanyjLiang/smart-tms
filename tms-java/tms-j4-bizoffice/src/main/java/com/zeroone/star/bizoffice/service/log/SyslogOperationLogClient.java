package com.zeroone.star.bizoffice.service.log;

import com.zeroone.star.project.dto.j4.bizoffice.log.OperatorLogAddDTO;
import com.zeroone.star.project.vo.JsonVO;
import org.springframework.cloud.openfeign.FeignClient;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;

/**
 * <p>
 * 描述：系统日志服务远程客户端，用于写入操作日志
 * </p>
 * <p>说明：syslog 服务配置了 context-path=/syslog，故 path 必须带上 /syslog 前缀</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author william
 * @version 1.0.0
 */
@FeignClient(name = "${sn.syslog:SYSLOG}", path = "/syslog")
public interface SyslogOperationLogClient {

    /**
     * 新增操作日志
     * @param addDTO 操作日志数据对象
     * @return 新增的操作日志主键ID
     */
    @PostMapping("/operate-log/add")
    JsonVO<Long> addOperatorLog(@RequestBody OperatorLogAddDTO addDTO);
}
