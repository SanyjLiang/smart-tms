package com.zeroone.star.j9.transport;

import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.zeroone.star.j9.transport.contract.mapper.ContractMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillExceptionMapper;
import com.zeroone.star.project.query.j9.contract.ContractQuery;
import org.apache.ibatis.mapping.BoundSql;
import org.junit.jupiter.api.Test;
import java.time.LocalDateTime;
import java.util.*;
import static org.junit.jupiter.api.Assertions.*;

class TransportMapperSqlTest {
    private final MybatisConfiguration config = new MybatisConfiguration();
    TransportMapperSqlTest() {
        config.setMapUnderscoreToCamelCase(true);
        config.addMapper(ContractMapper.class); config.addMapper(WaybillExceptionMapper.class);
    }
    private BoundSql sql(Class<?> mapper, String method, Map<String,Object> parameters) {
        return config.getMappedStatement(mapper.getName()+"."+method).getBoundSql(parameters);
    }
    @Test void combinedFiltersBindParametersWithoutInterpolatingKeywords() {
        ContractQuery query = new ContractQuery(); query.setKeywords("' OR 1=1 --");
        query.setStatus(0); query.setContractType(1);
        Map<String,Object> args = new HashMap<>(); args.put("query",query); args.put("enterpriseId",1L);
        args.put("startTime",LocalDateTime.of(2026,11,1,0,0)); args.put("endTime",LocalDateTime.of(2026,12,1,0,0));
        BoundSql bound = sql(ContractMapper.class,"selectContractPage",args);
        String text = bound.getSql().replaceAll("\\s+"," ");
        assertTrue(text.contains("c.status = ?")); assertTrue(text.contains("c.contract_type = ?"));
        assertTrue(text.contains("c.create_time >= ?")); assertTrue(text.contains("c.create_time < ?"));
        assertTrue(text.contains("c.deleted_flag = 0 AND c.enterprise_id = ?"));
        assertFalse(text.contains(query.getKeywords())); assertFalse(text.toLowerCase().contains("select *"));
        assertEquals(8,bound.getParameterMappings().size());
    }
    @Test void absentFiltersProduceNoDateOrStatusCondition() {
        Map<String,Object> args = new HashMap<>(); args.put("query",new ContractQuery()); args.put("enterpriseId",1L);
        args.put("startTime",null); args.put("endTime",null);
        String text = sql(ContractMapper.class,"selectContractPage",args).getSql();
        assertFalse(text.contains("c.status =")); assertFalse(text.contains("LIKE"));
        assertEquals(1,sql(ContractMapper.class,"selectContractPage",args).getParameterMappings().size());
    }
    @Test void attachmentLookupSupportsIdsAndKeysAndSafeEmptyInput() {
        BoundSql bound = sql(ContractMapper.class,"selectFiles",Map.of("ids",List.of(151L),"keys",List.of("a.pdf")));
        assertEquals(2,bound.getParameterMappings().size());
        assertTrue(bound.getSql().contains("OR file_key IN"));
        assertTrue(sql(ContractMapper.class,"selectFiles",Map.of("ids",List.of(),"keys",List.of())).getSql().contains("1 = 0"));
    }
    @Test void exceptionQueryExcludesDeletedAndOtherEnterprises() {
        String text = sql(WaybillExceptionMapper.class,"selectExceptionList",Map.of("waybillId",15L,"enterpriseId",1L)).getSql();
        assertTrue(text.contains("e.deleted_flag = 0")); assertTrue(text.contains("w.enterprise_id = ?"));
        assertTrue(text.contains("WHEN 10")); assertTrue(text.contains("WHEN 20"));
        assertTrue(text.contains("e.exception_id DESC"));
    }
}
