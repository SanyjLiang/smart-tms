package com.zeroone.star.j9.transport.contract.mapper;

import com.zeroone.star.j9.transport.contract.entity.ContractDO;
import lombok.Getter;
import lombok.Setter;

/** Database query result; attachment storage is converted in the service.
 * 接收多表查询 */
@Getter
@Setter
public class ContractListRow extends ContractDO {
    private String contractTypeName;
    private String responsibleUserName;
    private String createUserName;
}
